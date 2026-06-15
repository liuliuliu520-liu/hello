#ifndef PROJECT_H
#define PROJECT_H

#include "Entity.h"

#include <string>
#include <vector>

enum class ProjectStatus {
    Planning,
    Developing,
    Testing,
    Finished
};

std::string toString(ProjectStatus status);

class Project final : public Entity {
public:
    Project(int id, std::string name, std::string description, ProjectStatus status);

    const std::string& getDescription() const;
    void setDescription(const std::string& description);

    ProjectStatus getStatus() const;
    void setStatus(ProjectStatus status);

    const std::vector<int>& getTaskIds() const;
    void addTask(int taskId);
    void removeTask(int taskId);

    std::string getTypeName() const override;
    void display() const override;

private:
    std::string description_;
    ProjectStatus status_;
    std::vector<int> taskIds_;
};

#endif
