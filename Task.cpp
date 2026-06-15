#include "Task.h"

#include <iostream>
#include <utility>

std::string toString(TaskStatus status) {
    switch (status) {
        case TaskStatus::Todo:
            return "待处理";
        case TaskStatus::Doing:
            return "进行中";
        case TaskStatus::Done:
            return "已完成";
    }
    return "未知";
}

Task::Task(int id, std::string name, std::string detail, int projectId, TaskStatus status)
    : Entity(id, std::move(name)),
      detail_(std::move(detail)),
      projectId_(projectId),
      status_(status) {}

const std::string& Task::getDetail() const {
    return detail_;
}

void Task::setDetail(const std::string& detail) {
    detail_ = detail;
}

int Task::getProjectId() const {
    return projectId_;
}

TaskStatus Task::getStatus() const {
    return status_;
}

void Task::setStatus(TaskStatus status) {
    status_ = status;
}

std::optional<int> Task::getAssigneeId() const {
    return assigneeId_;
}

void Task::assignTo(int developerId) {
    assigneeId_ = developerId;
}

void Task::clearAssignee() {
    assigneeId_.reset();
}

std::string Task::getTypeName() const {
    return "任务";
}

void Task::display() const {
    std::cout << "编号: " << id_
              << " | 名称: " << name_
              << " | 所属项目编号: " << projectId_
              << " | 状态: " << toString(status_)
              << " | 负责人编号: ";

    if (assigneeId_.has_value()) {
        std::cout << assigneeId_.value();
    } else {
        std::cout << "未分配";
    }

    std::cout << " | 说明: " << detail_ << '\n';
}

