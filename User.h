#ifndef USER_H
#define USER_H

#include "Entity.h"

#include <string>
#include <vector>

enum class Role {
    Admin,
    Developer
};

class User : public Entity {
public:
    User(int id, std::string name, std::string phone);
    ~User() override = default;

    const std::string& getPhone() const;
    void setPhone(const std::string& phone);

    virtual Role getRole() const = 0;
    virtual std::string getPermissionDescription() const = 0;

protected:
    std::string phone_;
};

class Admin final : public User {
public:
    Admin(int id, std::string name, std::string phone, std::string department);

    const std::string& getDepartment() const;
    void setDepartment(const std::string& department);

    Role getRole() const override;
    std::string getPermissionDescription() const override;
    std::string getTypeName() const override;
    void display() const override;

private:
    std::string department_;
};

class Developer final : public User {
public:
    Developer(int id, std::string name, std::string phone, std::string skill);

    const std::string& getSkill() const;
    void setSkill(const std::string& skill);
    const std::vector<int>& getTaskIds() const;

    void assignTask(int taskId);
    void removeTask(int taskId);

    Role getRole() const override;
    std::string getPermissionDescription() const override;
    std::string getTypeName() const override;
    void display() const override;

private:
    std::string skill_;
    std::vector<int> taskIds_;
};

#endif
