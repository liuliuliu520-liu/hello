#include "Entity.h"

#include <utility>

Entity::Entity(int id, std::string name)
    : id_(id), name_(std::move(name)) {}

int Entity::getId() const {
    return id_;
}

const std::string& Entity::getName() const {
    return name_;
}

void Entity::setName(const std::string& newName) {
    name_ = newName;
}

