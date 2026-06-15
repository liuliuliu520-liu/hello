#ifndef ENTITY_H
#define ENTITY_H

#include <string>

class Entity {
public:
    Entity(int id, std::string name);
    virtual ~Entity() = default;

    int getId() const;
    const std::string& getName() const;
    void setName(const std::string& newName);

    virtual void display() const = 0;
    virtual std::string getTypeName() const = 0;

protected:
    int id_;
    std::string name_;
};

#endif
