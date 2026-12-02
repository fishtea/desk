#include "file_index.h"
#include "task_plan.h"
#include "crash_handler.h"
#include "runtime_paths.h"
#include "runtime_health.h"
#include <iostream>
#include <cstdio>
#include <string>
#ifdef AI_FILE_MANAGER_WITH_QT
#include <QApplication>
#include <QQmlApplicationEngine>
#include <QUrl>
#include <QQmlContext>
#include "qt_controller.h"
#include <QSystemTrayIcon>
#include <QMenu>
#include <QAction>
#include <QMessageBox>
#include <QWindow>
#include <QLocalServer>
#include <QLocalSocket>
#endif

int main(int argc, char *argv[]) {
    aifm::CrashHandler::install(aifm::RuntimePaths::crash_dir());
#ifdef AI_FILE_MANAGER_WITH_QT
    QApplication app(argc, argv);
    QLocalServer instance_server;
    const QString instance_name = QStringLiteral("AIFileManager.SingleInstance");
    if (!instance_server.listen(instance_name)) {
        QLocalSocket socket; socket.connectToServer(instance_name); if (socket.waitForConnected(500)) { QByteArray payload; for (int i = 1; i < argc; ++i) { if (i > 1) payload += '\0'; payload += argv[i]; } socket.write(payload); socket.flush(); socket.waitForBytesWritten(500); return 0; }
        QLocalServer::removeServer(instance_name); if (!instance_server.listen(instance_name)) return 2;
    }
#endif
    const auto health = aifm::RuntimeHealth::check(aifm::RuntimePaths::engine_dir(), aifm::RuntimePaths::data_dir());
#ifdef AI_FILE_MANAGER_WITH_QT
    for (const auto& issue : health.issues) fprintf(stderr, "[%s] %s\n", issue.fatal ? "fatal" : "warning", issue.message.c_str());
    if (!health.ok) { QString details; for (const auto& issue : health.issues) if (issue.fatal) details += QString::fromStdString(issue.message) + "\n"; QMessageBox::critical(nullptr, QStringLiteral("AI 文件管家无法启动"), details + QStringLiteral("\n请重新安装完整版本或修复 engines 目录。")); return 2; }
#endif
#ifdef AI_FILE_MANAGER_WITH_QT
    QSystemTrayIcon tray;
    tray.setToolTip(QStringLiteral("AI 文件管家"));
    QMenu tray_menu;
    QAction show_action(QStringLiteral("显示主窗口"));
    QAction quit_action(QStringLiteral("退出"));
    tray_menu.addAction(&show_action); tray_menu.addSeparator(); tray_menu.addAction(&quit_action);
    tray.setContextMenu(&tray_menu);
    QObject::connect(&quit_action, &QAction::triggered, &app, &QCoreApplication::quit);
    QQmlApplicationEngine engine;
    QString health_message;
    for (const auto& issue : health.issues) health_message += QString::fromStdString(issue.message) + "\n";
    if (health_message.isEmpty()) health_message = QStringLiteral("运行环境检查通过");
    QString selected_path;
    for (int i = 1; i + 1 < argc; ++i) if (std::string(argv[i]) == "--selected") selected_path = QString::fromLocal8Bit(argv[i + 1]);
    QtController controller(health_message, selected_path);
    QObject::connect(&instance_server, &QLocalServer::newConnection, [&] { auto* socket = instance_server.nextPendingConnection(); if (!socket) return; QObject::connect(socket, &QLocalSocket::readyRead, [socket, &controller] { const auto parts = socket->readAll().split('\0'); for (int i = 0; i + 1 < parts.size(); ++i) if (parts[i] == "--selected") controller.setSelectedPath(QString::fromLocal8Bit(parts[i + 1])); socket->deleteLater(); }); });
    engine.rootContext()->setContextProperty("core", &controller);
    engine.load(QUrl(QStringLiteral("qrc:/qml/Main.qml")));
    if (engine.rootObjects().isEmpty()) return 1;
    QObject::connect(&show_action, &QAction::triggered, [&engine] { if (!engine.rootObjects().isEmpty()) { auto* window = qobject_cast<QWindow*>(engine.rootObjects().first()); if (window) { window->show(); window->raise(); window->requestActivate(); } } });
    tray.show();
    return app.exec();
#else
    const auto plan = aifm::plan_from_text(argc > 1 ? argv[1] : "", {});
    std::cout << "AI File Manager core " << plan.schema_version << "\n";
    std::cout << "steps=" << plan.steps.size() << ", confirmation=" << (plan.requires_user_click ? "required" : "none") << "\n";
    return 0;
#endif
}








