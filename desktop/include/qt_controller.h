#pragma once
#include "task_runtime.h"
#include <QObject>
#include <QString>
#include <memory>

class QtController final : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString status READ status NOTIFY statusChanged)
    Q_PROPERTY(QString planPreview READ planPreview NOTIFY planChanged)
    Q_PROPERTY(QString healthMessage READ healthMessage CONSTANT)
    Q_PROPERTY(QString selectedPath READ selectedPath NOTIFY selectedPathChanged)
public:
    explicit QtController(QString health_message = {}, QString selected_path = {}, QObject* parent = nullptr);
    QString status() const { return status_; }
    QString planPreview() const { return plan_preview_; }
    QString healthMessage() const { return health_message_; }
    QString selectedPath() const { return selected_path_; }
    Q_INVOKABLE void preview(const QString& text);
    Q_INVOKABLE void confirmAndStart();
    Q_INVOKABLE void finishSuccess();
    Q_INVOKABLE void cancel();
    Q_INVOKABLE void undo();
    Q_INVOKABLE void setSelectedPath(const QString& path);
signals:
    void statusChanged();
    void planChanged();
    void selectedPathChanged();
private:
    void setStatus(const QString& value);
    QString status_{QStringLiteral("等待输入")};
    QString plan_preview_;
    QString health_message_;
    QString selected_path_;
    std::unique_ptr<aifm::TaskRuntime> runtime_;
};






