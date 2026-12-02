// node.h
#pragma once

#include <string>
#include <map>
#include <memory>
#include <vector>

enum class NodeType {
    FILE,
    DIRECTORY
};

class Node {
public:
    NodeType type;
    std::string name;
    Node* parent;
    
    std::string content;
    
    std::map<std::string, std::unique_ptr<Node>> children; 

    Node(NodeType type, const std::string& name, Node* parent = nullptr) 
        : type(type), name(name), parent(parent) {}

    size_t size() const {
        return (type == NodeType::DIRECTORY) ? 4096 : content.size();
    }

    bool isDirectory() const { return type == NodeType::DIRECTORY; }
    bool isFile() const { return type == NodeType::FILE; }

    bool isDescendantOf(const Node* potentialAncestor) const {
        const Node* current = this->parent;
        while (current != nullptr) {
            if (current == potentialAncestor) return true;
            current = current->parent;
        }
        return false;
    }
};