#ifndef PROJECT_SYSTEM_H
#define PROJECT_SYSTEM_H

#include "Project.h"
#include "Task.h"
#include "User.h"

#include <memory>
#include <optional>
#include <string>
#include <vector>

class ProjectSystem {
public:
    ProjectSystem();

    void run();

private:
    std::vector<std::unique_ptr<User>> users_;
    std::vector<Project> projects_;
    std::vector<Task> tasks_;

    int nextUserId_;
    int nextProjectId_;
    int nextTaskId_;

    void seedData();
    void showMainMenu() const;
    void handleChoice(int choice);

    void addAdmin();
    void addDeveloper();
    void listUsers() const;

    void addProject();
    void listProjects() const;
    void changeProjectStatus();

    void addTask();
    void assignTask();
    void changeTaskStatus();
    void listTasks() const;
    void showStatistics() const;

    User* findUserById(int id);
    const User* findUserById(int id) const;
    Developer* findDeveloperById(int id);
    Project* findProjectById(int id);
    const Project* findProjectById(int id) const;
    Task* findTaskById(int id);
    const Task* findTaskById(int id) const;

    static std::string readLine(const std::string& prompt);
    static int readInt(const std::string& prompt);
    static ProjectStatus readProjectStatus();
    static TaskStatus readTaskStatus();
    static void pause();
};

#endif
