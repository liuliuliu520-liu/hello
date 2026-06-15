#ifndef TASK_H
#define TASK_H

#include "Entity.h"

#include <optional>
#include <string>

enum class TaskStatus {
    Todo,
    Doing,
    Done
};

std::string toString(TaskStatus status);

class Task final : public Entity {
public:
    Task(int id, std::string name, std::string detail, int projectId, TaskStatus status);

    const std::string& getDetail() const;
    void setDetail(const std::string& detail);

    int getProjectId() const;

    TaskStatus getStatus() const;
    void setStatus(TaskStatus status);

    std::optional<int> getAssigneeId() const;
    void assignTo(int developerId);
    void clearAssignee();

    std::string getTypeName() const override;
    void display() const override;

private:
    std::string detail_;
    int projectId_;
    TaskStatus status_;
    std::optional<int> assigneeId_;
};

#endif
