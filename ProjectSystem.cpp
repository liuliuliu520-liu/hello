#include "ProjectSystem.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>
#include <numeric>
#include <utility>

ProjectSystem::ProjectSystem()
    : nextUserId_(1), nextProjectId_(1), nextTaskId_(1) {
    seedData();
}

void ProjectSystem::run() {
    bool running = true;
    while (running) {
        showMainMenu();
        const int choice = readInt("请输入操作编号: ");
        if (choice == 0) {
            running = false;
            std::cout << "已退出系统，感谢使用。\n";
        } else {
            handleChoice(choice);
            if (choice >= 1 && choice <= 10) {
                pause();
            }
        }
    }
}

void ProjectSystem::seedData() {
    users_.push_back(std::make_unique<Admin>(nextUserId_++, "张老师", "13800000001", "软件工程教研室"));
    users_.push_back(std::make_unique<Developer>(nextUserId_++, "李明", "13800000002", "C++/数据库"));
    users_.push_back(std::make_unique<Developer>(nextUserId_++, "王芳", "13800000003", "测试/文档"));

    projects_.emplace_back(nextProjectId_++, "课程设计管理系统", "用于管理课程设计项目、任务和人员。", ProjectStatus::Developing);
    tasks_.emplace_back(nextTaskId_++, "完成类设计", "设计实体类、用户类和系统管理类。", 1, TaskStatus::Doing);
    tasks_.emplace_back(nextTaskId_++, "撰写项目报告", "整理需求分析、设计说明和运行截图说明。", 1, TaskStatus::Todo);

    if (auto* project = findProjectById(1)) {
        project->addTask(1);
        project->addTask(2);
    }
    if (auto* developer = findDeveloperById(2)) {
        developer->assignTask(1);
    }
    if (auto* task = findTaskById(1)) {
        task->assignTo(2);
    }
}

void ProjectSystem::showMainMenu() const {
    std::cout << "\n========================================\n";
    std::cout << "        软件项目任务信息管理系统\n";
    std::cout << "========================================\n";
    std::cout << " 1. 添加管理员\n";
    std::cout << " 2. 添加开发人员\n";
    std::cout << " 3. 查看所有用户\n";
    std::cout << " 4. 添加项目\n";
    std::cout << " 5. 查看所有项目\n";
    std::cout << " 6. 修改项目状态\n";
    std::cout << " 7. 添加任务\n";
    std::cout << " 8. 分配任务\n";
    std::cout << " 9. 修改任务状态\n";
    std::cout << "10. 查看所有任务\n";
    std::cout << "11. 查看统计信息\n";
    std::cout << " 0. 退出系统\n";
    std::cout << "========================================\n";
}

void ProjectSystem::handleChoice(int choice) {
    switch (choice) {
        case 1:
            addAdmin();
            break;
        case 2:
            addDeveloper();
            break;
        case 3:
            listUsers();
            break;
        case 4:
            addProject();
            break;
        case 5:
            listProjects();
            break;
        case 6:
            changeProjectStatus();
            break;
        case 7:
            addTask();
            break;
        case 8:
            assignTask();
            break;
        case 9:
            changeTaskStatus();
            break;
        case 10:
            listTasks();
            break;
        case 11:
            showStatistics();
            pause();
            break;
        default:
            std::cout << "无效操作，请重新选择。\n";
            pause();
            break;
    }
}

void ProjectSystem::addAdmin() {
    std::cout << "\n【添加管理员】\n";
    auto name = readLine("姓名: ");
    auto phone = readLine("电话: ");
    auto department = readLine("部门: ");

    users_.push_back(std::make_unique<Admin>(nextUserId_++, std::move(name), std::move(phone), std::move(department)));
    std::cout << "管理员添加成功。\n";
}

void ProjectSystem::addDeveloper() {
    std::cout << "\n【添加开发人员】\n";
    auto name = readLine("姓名: ");
    auto phone = readLine("电话: ");
    auto skill = readLine("主要技能: ");

    users_.push_back(std::make_unique<Developer>(nextUserId_++, std::move(name), std::move(phone), std::move(skill)));
    std::cout << "开发人员添加成功。\n";
}

void ProjectSystem::listUsers() const {
    std::cout << "\n【用户列表】\n";
    if (users_.empty()) {
        std::cout << "暂无用户信息。\n";
        return;
    }

    for (const auto& user : users_) {
        user->display();
    }
}

void ProjectSystem::addProject() {
    std::cout << "\n【添加项目】\n";
    auto name = readLine("项目名称: ");
    auto description = readLine("项目描述: ");
    auto status = readProjectStatus();

    projects_.emplace_back(nextProjectId_++, std::move(name), std::move(description), status);
    std::cout << "项目添加成功。\n";
}

void ProjectSystem::listProjects() const {
    std::cout << "\n【项目列表】\n";
    if (projects_.empty()) {
        std::cout << "暂无项目信息。\n";
        return;
    }

    for (const auto& project : projects_) {
        project.display();
    }
}

void ProjectSystem::changeProjectStatus() {
    std::cout << "\n【修改项目状态】\n";
    listProjects();
    const int projectId = readInt("请输入项目编号: ");
    auto* project = findProjectById(projectId);
    if (project == nullptr) {
        std::cout << "未找到该项目。\n";
        return;
    }

    const auto status = readProjectStatus();
    project->setStatus(status);
    std::cout << "项目状态已修改为: " << toString(status) << '\n';
}

void ProjectSystem::addTask() {
    std::cout << "\n【添加任务】\n";
    if (projects_.empty()) {
        std::cout << "请先添加项目，再添加任务。\n";
        return;
    }

    listProjects();
    const int projectId = readInt("所属项目编号: ");
    auto* project = findProjectById(projectId);
    if (project == nullptr) {
        std::cout << "未找到该项目，任务添加失败。\n";
        return;
    }

    auto name = readLine("任务名称: ");
    auto detail = readLine("任务说明: ");
    auto status = readTaskStatus();
    const int taskId = nextTaskId_++;

    tasks_.emplace_back(taskId, std::move(name), std::move(detail), projectId, status);
    project->addTask(taskId);
    std::cout << "任务添加成功。\n";
}

void ProjectSystem::assignTask() {
    std::cout << "\n【分配任务】\n";
    if (tasks_.empty()) {
        std::cout << "暂无任务可分配。\n";
        return;
    }

    listTasks();
    const int taskId = readInt("请输入任务编号: ");
    auto* task = findTaskById(taskId);
    if (task == nullptr) {
        std::cout << "未找到该任务。\n";
        return;
    }

    std::cout << "\n可选开发人员:\n";
    bool hasDeveloper = false;
    for (const auto& user : users_) {
        if (user->getRole() == Role::Developer) {
            user->display();
            hasDeveloper = true;
        }
    }

    if (!hasDeveloper) {
        std::cout << "暂无开发人员，请先添加开发人员。\n";
        return;
    }

    const int developerId = readInt("请输入开发人员编号: ");
    auto* developer = findDeveloperById(developerId);
    if (developer == nullptr) {
        std::cout << "未找到该开发人员。\n";
        return;
    }

    if (const auto oldAssignee = task->getAssigneeId(); oldAssignee.has_value()) {
        if (auto* oldDeveloper = findDeveloperById(oldAssignee.value())) {
            oldDeveloper->removeTask(taskId);
        }
    }

    task->assignTo(developerId);
    developer->assignTask(taskId);
    std::cout << "任务已分配给 " << developer->getName() << "。\n";
}

void ProjectSystem::changeTaskStatus() {
    std::cout << "\n【修改任务状态】\n";
    listTasks();
    const int taskId = readInt("请输入任务编号: ");
    auto* task = findTaskById(taskId);
    if (task == nullptr) {
        std::cout << "未找到该任务。\n";
        return;
    }

    const auto status = readTaskStatus();
    task->setStatus(status);
    std::cout << "任务状态已修改为: " << toString(status) << '\n';
}

void ProjectSystem::listTasks() const {
    std::cout << "\n【任务列表】\n";
    if (tasks_.empty()) {
        std::cout << "暂无任务信息。\n";
        return;
    }

    for (const auto& task : tasks_) {
        task.display();
    }
}

void ProjectSystem::showStatistics() const {
    std::cout << "\n【统计信息】\n";
    const auto adminCount = std::count_if(users_.begin(), users_.end(), [](const auto& user) {
        return user->getRole() == Role::Admin;
    });
    const auto developerCount = std::count_if(users_.begin(), users_.end(), [](const auto& user) {
        return user->getRole() == Role::Developer;
    });
    const auto todoCount = std::count_if(tasks_.begin(), tasks_.end(), [](const auto& task) {
        return task.getStatus() == TaskStatus::Todo;
    });
    const auto doingCount = std::count_if(tasks_.begin(), tasks_.end(), [](const auto& task) {
        return task.getStatus() == TaskStatus::Doing;
    });
    const auto doneCount = std::count_if(tasks_.begin(), tasks_.end(), [](const auto& task) {
        return task.getStatus() == TaskStatus::Done;
    });

    std::cout << "管理员数量: " << adminCount << '\n';
    std::cout << "开发人员数量: " << developerCount << '\n';
    std::cout << "项目数量: " << projects_.size() << '\n';
    std::cout << "任务总数: " << tasks_.size() << '\n';
    std::cout << "待处理任务: " << todoCount << '\n';
    std::cout << "进行中任务: " << doingCount << '\n';
    std::cout << "已完成任务: " << doneCount << '\n';

    if (!tasks_.empty()) {
        const auto percent = static_cast<double>(doneCount) * 100.0 / static_cast<double>(tasks_.size());
        std::cout << "任务完成率: " << std::fixed << std::setprecision(1) << percent << "%\n";
    }
}

User* ProjectSystem::findUserById(int id) {
    const auto found = std::find_if(users_.begin(), users_.end(), [id](const auto& user) {
        return user->getId() == id;
    });
    return found == users_.end() ? nullptr : found->get();
}

const User* ProjectSystem::findUserById(int id) const {
    const auto found = std::find_if(users_.begin(), users_.end(), [id](const auto& user) {
        return user->getId() == id;
    });
    return found == users_.end() ? nullptr : found->get();
}

Developer* ProjectSystem::findDeveloperById(int id) {
    auto* user = findUserById(id);
    if (user == nullptr || user->getRole() != Role::Developer) {
        return nullptr;
    }
    return dynamic_cast<Developer*>(user);
}

Project* ProjectSystem::findProjectById(int id) {
    const auto found = std::find_if(projects_.begin(), projects_.end(), [id](const auto& project) {
        return project.getId() == id;
    });
    return found == projects_.end() ? nullptr : &(*found);
}

const Project* ProjectSystem::findProjectById(int id) const {
    const auto found = std::find_if(projects_.begin(), projects_.end(), [id](const auto& project) {
        return project.getId() == id;
    });
    return found == projects_.end() ? nullptr : &(*found);
}

Task* ProjectSystem::findTaskById(int id) {
    const auto found = std::find_if(tasks_.begin(), tasks_.end(), [id](const auto& task) {
        return task.getId() == id;
    });
    return found == tasks_.end() ? nullptr : &(*found);
}

const Task* ProjectSystem::findTaskById(int id) const {
    const auto found = std::find_if(tasks_.begin(), tasks_.end(), [id](const auto& task) {
        return task.getId() == id;
    });
    return found == tasks_.end() ? nullptr : &(*found);
}

std::string ProjectSystem::readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string value;
    std::getline(std::cin, value);
    while (value.empty()) {
        std::cout << "输入不能为空，请重新输入: ";
        std::getline(std::cin, value);
    }
    return value;
}

int ProjectSystem::readInt(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        int value = 0;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }

        std::cout << "请输入有效整数。\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

ProjectStatus ProjectSystem::readProjectStatus() {
    while (true) {
        std::cout << "请选择项目状态: 1.规划中 2.开发中 3.测试中 4.已完成\n";
        const int choice = readInt("状态编号: ");
        switch (choice) {
            case 1:
                return ProjectStatus::Planning;
            case 2:
                return ProjectStatus::Developing;
            case 3:
                return ProjectStatus::Testing;
            case 4:
                return ProjectStatus::Finished;
            default:
                std::cout << "状态编号无效，请重新选择。\n";
                break;
        }
    }
}

TaskStatus ProjectSystem::readTaskStatus() {
    while (true) {
        std::cout << "请选择任务状态: 1.待处理 2.进行中 3.已完成\n";
        const int choice = readInt("状态编号: ");
        switch (choice) {
            case 1:
                return TaskStatus::Todo;
            case 2:
                return TaskStatus::Doing;
            case 3:
                return TaskStatus::Done;
            default:
                std::cout << "状态编号无效，请重新选择。\n";
                break;
        }
    }
}

void ProjectSystem::pause() {
    std::cout << "\n按回车键返回主菜单...";
    std::cin.get();
}

