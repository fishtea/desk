#include "qt_controller.h"
#include "ipc_protocol.h"
#include <utility>
#include <vector>

QtController::QtController(QString health_message, QString selected_path, QObject* parent) : QObject(parent), health_message_(std::move(health_message)), selected_path_(std::move(selected_path)) {}
void QtController::setSelectedPath(const QString& path) { if (selected_path_ == path) return; selected_path_ = path; emit selectedPathChanged(); }
void QtController::setStatus(const QString& value) { if (status_ == value) return; status_ = value; emit statusChanged(); }
void QtController::preview(const QString& text) {
    std::vector<std::string> inputs;
    if (!selected_path_.isEmpty()) inputs.push_back(selected_path_.toStdString());
    const auto plan = aifm::plan_from_text(text.toStdString(), inputs);
    runtime_ = std::make_unique<aifm::TaskRuntime>(plan);
    plan_preview_ = QString::fromStdString(aifm::task_plan_json(plan));
    emit planChanged();
    setStatus(runtime_->state() == aifm::TaskState::AwaitingConfirmation ? QStringLiteral("计划已生成，等待确认") : QStringLiteral("计划已生成，可执行"));
}
void QtController::confirmAndStart() {
    if (!runtime_) { setStatus(QStringLiteral("请先生成执行计划")); return; }
    if (runtime_->state() == aifm::TaskState::AwaitingConfirmation && !runtime_->confirm()) { setStatus(QStringLiteral("确认失败")); return; }
    if (!runtime_->start()) { setStatus(QStringLiteral("当前状态不允许执行")); return; }
    setStatus(QStringLiteral("Core 执行中"));
}
void QtController::finishSuccess() { if (runtime_ && runtime_->succeed()) setStatus(QStringLiteral("执行成功，可撤销")); }
void QtController::cancel() { if (runtime_ && runtime_->cancel()) setStatus(QStringLiteral("任务已取消")); }
void QtController::undo() { if (runtime_ && runtime_->undo()) setStatus(QStringLiteral("已撤销上次操作")); else setStatus(QStringLiteral("当前没有可撤销任务")); }







