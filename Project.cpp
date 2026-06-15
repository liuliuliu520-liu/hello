#include "Project.h"

#include <algorithm>
#include <iostream>
#include <utility>

std::string toString(ProjectStatus status) {
    switch (status) {
        case ProjectStatus::Planning:
            return "规划中";
        case ProjectStatus::Developing:
            return "开发中";
        case ProjectStatus::Testing:
            return "测试中";
        case ProjectStatus::Finished:
            return "已完成";
    }
    return "未知";
}

Project::Project(int id, std::string name, std::string description, ProjectStatus status)
    : Entity(id, std::move(name)),
      description_(std::move(description)),
      status_(status) {}

const std::string& Project::getDescription() const {
    return description_;
}

void Project::setDescription(const std::string& description) {
    description_ = description;
}

ProjectStatus Project::getStatus() const {
    return status_;
}

void Project::setStatus(ProjectStatus status) {
    status_ = status;
}

const std::vector<int>& Project::getTaskIds() const {
    return taskIds_;
}

void Project::addTask(int taskId) {
    const auto found = std::find(taskIds_.begin(), taskIds_.end(), taskId);
    if (found == taskIds_.end()) {
        taskIds_.push_back(taskId);
    }
}

void Project::removeTask(int taskId) {
    taskIds_.erase(std::remove(taskIds_.begin(), taskIds_.end(), taskId), taskIds_.end());
}

std::string Project::getTypeName() const {
    return "项目";
}

void Project::display() const {
    std::cout << "编号: " << id_
              << " | 名称: " << name_
              << " | 状态: " << toString(status_)
              << " | 任务数: " << taskIds_.size()
              << " | 描述: " << description_ << '\n';
}

