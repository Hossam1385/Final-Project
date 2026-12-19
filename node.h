#pragma once
#include <string>
#include <map>
#include <memory>
#include <vector>

class Node {
private:
    std::string name;
    Node* parent;
    std::map<std::string, std::unique_ptr<Node>> children;

public:
    Node(const std::string& name, Node* parent = nullptr)
        : name(name), parent(parent) {}
    virtual ~Node() = default;

    virtual bool isDirectory() const = 0;
    virtual bool isFile() const = 0;
    virtual size_t size() const = 0;
    virtual std::string getContent() const = 0;
    virtual void setContent(const std::string&) = 0;
    virtual void appendContent(const std::string&) = 0;

    const std::string& getName() const { return name; }
    void setName(const std::string& n) { name = n; }
    Node* getParent() const { return parent; }
    void setParent(Node* p) { parent = p; }
    std::map<std::string, std::unique_ptr<Node>>& getChildren() { return children; }
    const std::map<std::string, std::unique_ptr<Node>>& getChildren() const { return children; }

    bool isDescendantOf(const Node* potentialAncestor) const {
        const Node* current = this->parent;
        while (current != nullptr) {
            if (current == potentialAncestor) return true;
            current = current->parent;
        }
        return false;
    }
};

class File : public Node {
private:
    std::string content;
public:
    File(const std::string& name, Node* parent = nullptr)
        : Node(name, parent), content("") {}

    bool isDirectory() const override { return false; }
    bool isFile() const override { return true; }
    size_t size() const override { return content.size(); }
    std::string getContent() const override { return content; }
    void setContent(const std::string& c) override { content = c; }
    void appendContent(const std::string& c) override { content += c; }
};

class Directory : public Node {
public:
    Directory(const std::string& name, Node* parent = nullptr)
        : Node(name, parent) {}

    bool isDirectory() const override { return true; }
    bool isFile() const override { return false; }
    size_t size() const override { return 4096; }
    std::string getContent() const override { return ""; }
    void setContent(const std::string&) override {}
    void appendContent(const std::string&) override {}
};