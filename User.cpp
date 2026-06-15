#include "User.h"

#include <algorithm>
#include <iostream>
#include <utility>

User::User(int id, std::string name, std::string phone)
    : Entity(id, std::move(name)), phone_(std::move(phone)) {}

const std::string& User::getPhone() const {
    return phone_;
}

void User::setPhone(const std::string& phone) {
    phone_ = phone;
}

Admin::Admin(int id, std::string name, std::string phone, std::string department)
    : User(id, std::move(name), std::move(phone)), department_(std::move(department)) {}

const std::string& Admin::getDepartment() const {
    return department_;
}

void Admin::setDepartment(const std::string& department) {
    department_ = department;
}

Role Admin::getRole() const {
    return Role::Admin;
}

std::string Admin::getPermissionDescription() const {
    return "管理项目/任务/人员";
}

std::string Admin::getTypeName() const {
    return "管理员";
}

void Admin::display() const {
    std::cout << "编号: " << id_
              << " | 类型: " << getTypeName()
              << " | 姓名: " << name_
              << " | 电话: " << phone_
              << " | 部门: " << department_
              << " | 权限: " << getPermissionDescription() << '\n';
}

Developer::Developer(int id, std::string name, std::string phone, std::string skill)
    : User(id, std::move(name), std::move(phone)), skill_(std::move(skill)) {}

const std::string& Developer::getSkill() const {
    return skill_;
}

void Developer::setSkill(const std::string& skill) {
    skill_ = skill;
}

const std::vector<int>& Developer::getTaskIds() const {
    return taskIds_;
}

void Developer::assignTask(int taskId) {
    const auto alreadyAssigned = std::find(taskIds_.begin(), taskIds_.end(), taskId);
    if (alreadyAssigned == taskIds_.end()) {
        taskIds_.push_back(taskId);
    }
}

void Developer::removeTask(int taskId) {
    taskIds_.erase(std::remove(taskIds_.begin(), taskIds_.end(), taskId), taskIds_.end());
}

Role Developer::getRole() const {
    return Role::Developer;
}

std::string Developer::getPermissionDescription() const {
    return "查看并处理任务";
}

std::string Developer::getTypeName() const {
    return "开发人员";
}

void Developer::display() const {
    std::cout << "编号: " << id_
              << " | 类型: " << getTypeName()
              << " | 姓名: " << name_
              << " | 电话: " << phone_
              << " | 技能: " << skill_
              << " | 任务数: " << taskIds_.size()
              << " | 权限: " << getPermissionDescription() << '\n';
}
