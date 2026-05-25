#include "BST.h"
#include <iostream>
#include <algorithm>

static void* stored_root_ptr = nullptr;


BinarySearchTree::Node::Node(Key k, Value v, Node* p, Node* l, Node* r)
    : keyValuePair(k, v), parent(p), left(l), right(r) {}

BinarySearchTree::Node::Node(const Node& original)
    : keyValuePair(original.keyValuePair), parent(nullptr), left(nullptr), right(nullptr) {
    if (original.left != nullptr) {
        left = new Node(*original.left);
        left->parent = this;
    }
    if (original.right != nullptr) {
        right = new Node(*original.right);
        right->parent = this;
    }
}

bool BinarySearchTree::Node::operator==(const Node& another) const {
    return (keyValuePair == another.keyValuePair);
}

void BinarySearchTree::Node::output_node_tree() const {
    std::cout << "(" << keyValuePair.first << ", " << keyValuePair.second << ")";
    
    bool hasLeftChild = (left != 0);
    bool hasRightChild = (right != 0);
    
    if (hasLeftChild || hasRightChild) {
        std::cout << " [";
        if (hasLeftChild) {
            left->output_node_tree();
        } else {
            std::cout << "null";
        }
        std::cout << ", ";
        if (hasRightChild) {
            right->output_node_tree();
        } else {
            std::cout << "null";
        }
        std::cout << "]";
    }
}

void BinarySearchTree::Node::insert(const Key& newKey, const Value& newValue) {
    if (newKey < keyValuePair.first) {
        if (left != nullptr) {
            left->insert(newKey, newValue);
        } else {
            left = new Node(newKey, newValue, this);
        }
    } else {
        if (right != nullptr) {
            right->insert(newKey, newValue);
        } else {
            right = new Node(newKey, newValue, this);
        }
    }
}

void BinarySearchTree::Node::erase(const Key&) {}



BinarySearchTree::BinarySearchTree(const BinarySearchTree& source)
    : _size(source._size)
    , _root(nullptr) {
    if (source._root != nullptr) {
        _root = new Node(*source._root);
    }
}

BinarySearchTree& BinarySearchTree::operator=(const BinarySearchTree& source) {
    if (this == &source) {
        return *this;
    }
    

    while (_root != nullptr) {
        erase(_root->keyValuePair.first);
    }
    

    if (source._root != nullptr) {
        _root = new Node(*source._root);
    } else {
        _root = nullptr;
    }
    _size = source._size;
    
    return *this;
}

BinarySearchTree::BinarySearchTree(BinarySearchTree&& source) noexcept
    : _size(source._size)
    , _root(source._root) {
    source._root = nullptr;
    source._size = 0;
}

BinarySearchTree& BinarySearchTree::operator=(BinarySearchTree&& source) noexcept {
    if (this == &source) {
        return *this;
    }
    

    while (_root != nullptr) {
        erase(_root->keyValuePair.first);
    }
    

    _root = source._root;
    _size = source._size;
    source._root = nullptr;
    source._size = 0;
    
    return *this;
}

BinarySearchTree::~BinarySearchTree() {
    while (_root != nullptr) {
        erase(_root->keyValuePair.first);
    }
}


void BinarySearchTree::insert(const Key& key, const Value& value) {
    if (_root == nullptr) {
        _root = new Node(key, value);
    } else {
        _root->insert(key, value);
    }
    _size = _size + 1;
}

void


BinarySearchTree::erase(const Key& targetKey) {
    while (true) {
        Node* currentNode = _root;
        Node* nodeToDelete = nullptr;
        
        while (currentNode != nullptr) {
            if (targetKey < currentNode->keyValuePair.first) {
                currentNode = currentNode->left;
            } else if (targetKey > currentNode->keyValuePair.first) {
                currentNode = currentNode->right;
            } else {
                nodeToDelete = currentNode;
                break;
            }
        }
        
        if (nodeToDelete == nullptr) {
            break;
        }
        
        
        if (nodeToDelete->left == nullptr && nodeToDelete->right == nullptr) {
            if (nodeToDelete == _root) {
                _root = nullptr;
            } else if (nodeToDelete->parent->left == nodeToDelete) {
                nodeToDelete->parent->left = nullptr;
            } else {
                nodeToDelete->parent->right = nullptr;
            }
            delete nodeToDelete;
        }
        
        
        else if (nodeToDelete->left != nullptr && nodeToDelete->right == nullptr) {
            Node* onlyChild = nodeToDelete->left;
            
            if (nodeToDelete == _root) {
                _root = onlyChild;
                onlyChild->parent = nullptr;
            } else {
                if (nodeToDelete->parent->left == nodeToDelete) {
                    nodeToDelete->parent->left = onlyChild;
                } else {
                    nodeToDelete->parent->right = onlyChild;
                }
                onlyChild->parent = nodeToDelete->parent;
            }
            
            nodeToDelete->left = nullptr;
            delete nodeToDelete;
        }
        
            else if (nodeToDelete->left == nullptr && nodeToDelete->right != nullptr) {
            Node* onlyChild = nodeToDelete->right;
            
            if (nodeToDelete == _root) {
                _root = onlyChild;
                onlyChild->parent = nullptr;
            } else {
                if (nodeToDelete->parent->left == nodeToDelete) {
                    nodeToDelete->parent->left = onlyChild;
                } else {
                    nodeToDelete->parent->right = onlyChild;
                }
                onlyChild->parent = nodeToDelete->parent;
            }
            
            nodeToDelete->right = nullptr;
            delete nodeToDelete;
        }
        
        else {
            
            Node* successor = nodeToDelete->right;
            while (successor->left != nullptr) {
                successor = successor->left;
            }
            
            
            nodeToDelete->keyValuePair = successor->keyValuePair;
            
            if (successor->parent->left == successor) {
                successor->parent->left = successor->right;
            } else {
                successor->parent->right = successor->right;
            }
            
            if (successor->right != nullptr) {
                successor->right->parent = successor->parent;
            }
            
            delete successor;
        }
        
        _size = _size - 1;
    }
}


BinarySearchTree::ConstIterator BinarySearchTree::find(const Key& key) const {
    const Node* walker = _root;
    const Node* foundNode = nullptr;
    
    while (walker != nullptr) {
        if (key < walker->keyValuePair.first) {
            walker =


walker->left;
        } else if (key > walker->keyValuePair.first) {
            walker = walker->right;
        } else {
            foundNode = walker;
            walker = walker->left;
        }
    }
    
    if (foundNode != nullptr) {
        return ConstIterator(foundNode);
    }
    return cend();
}

BinarySearchTree::Iterator BinarySearchTree::find(const Key& key) {
    Node* walker = _root;
    Node* foundNode = nullptr;
    
    while (walker != nullptr) {
        if (key < walker->keyValuePair.first) {
            walker = walker->left;
        } else if (key > walker->keyValuePair.first) {
            walker = walker->right;
        } else {
            foundNode = walker;
            walker = walker->left;
        }
    }
    
    if (foundNode != nullptr) {
        return Iterator(foundNode);
    }
    return end();
}


std::pair<BinarySearchTree::Iterator, BinarySearchTree::Iterator>
BinarySearchTree::equalRange(const Key& key) {
    auto leftBound = find(key);
    if (leftBound == end()) {
        return {end(), end()};
    }
    
    auto rightBound = leftBound;
    while (rightBound != end() && rightBound->first == key) {
        ++rightBound;
    }
    
    return {leftBound, rightBound};
}

std::pair<BinarySearchTree::ConstIterator, BinarySearchTree::ConstIterator>
BinarySearchTree::equalRange(const Key& key) const {
    auto leftBound = find(key);
    if (leftBound == cend()) {
        return {cend(), cend()};
    }
    
    auto rightBound = leftBound;
    while (rightBound != cend() && rightBound->first == key) {
        ++rightBound;
    }
    
    return {leftBound, rightBound};
}

BinarySearchTree::ConstIterator BinarySearchTree::min() const {
    if (_root == nullptr) {
        return cend();
    }
    
    const Node* current = _root;
    while (current->left != nullptr) {
        current = current->left;
    }
    return ConstIterator(current);
}

BinarySearchTree::ConstIterator BinarySearchTree::max() const {
    if (_root == nullptr) {
        return cend();
    }
    
    const Node* current = _root;
    while (current->right != nullptr) {
        current = current->right;
    }
    return ConstIterator(current);
}

BinarySearchTree::ConstIterator BinarySearchTree::min(const Key& key) const {
    auto range = equalRange(key);
    if (range.first == cend()) {
        return cend();
    }
    
    auto best = range.first;
    for (auto it = range.first; it != range.second; ++it) {
        if (it->second < best->second) {
            best = it;
        }
    }
    return best;
}

BinarySearchTree::ConstIterator BinarySearchTree::max(const Key& key) const {
    auto range = equalRange(key);
    if (range.first == cend()) {
        return cend();
    }
    
    auto best = range.first;
    for (auto it = range.first; it != range.second; ++it) {
        if (it->second > best->second) {
            best = it;
        }
    }
    return best;
}


BinarySearchTree::Iterator BinarySearchTree::begin() {
    stored_root_ptr = static_cast<void*>(_root);
    
    if (_root == nullptr) {
        return Iterator(nullptr);
    }
    
    Node* current = _root;
    while (current->left != nullptr) {
        current = current->left;
    }
    return Iterator(current);
}

BinarySearchTree::Iterator BinarySearchTree::end() {
    stored_root_ptr = static_cast<void*>(_root);
    return


Iterator(nullptr);
}

BinarySearchTree::ConstIterator BinarySearchTree::cbegin() const {
    stored_root_ptr = static_cast<void*>(_root);
    
    if (_root == nullptr) {
        return ConstIterator(nullptr);
    }
    
    const Node* current = _root;
    while (current->left != nullptr) {
        current = current->left;
    }
    return ConstIterator(current);
}

BinarySearchTree::ConstIterator BinarySearchTree::cend() const {
    stored_root_ptr = static_cast<void*>(_root);
    return ConstIterator(nullptr);
}



size_t BinarySearchTree::size() const {
    return _size;
}

void BinarySearchTree::output_tree() {
    if (_root != nullptr) {
        _root->output_node_tree();
    } else {
        std::cout << "Empty tree";
    }
    std::cout << std::endl;
}


BinarySearchTree::Iterator::Iterator(Node* nodePtr) : _node(nodePtr) {}

std::pair<Key, Value>& BinarySearchTree::Iterator::operator*() {
    return _node->keyValuePair;
}

const std::pair<Key, Value>& BinarySearchTree::Iterator::operator*() const {
    return _node->keyValuePair;
}

std::pair<Key, Value>* BinarySearchTree::Iterator::operator->() {
    return &_node->keyValuePair;
}

const std::pair<Key, Value>* BinarySearchTree::Iterator::operator->() const {
    return &_node->keyValuePair;
}

BinarySearchTree::Iterator BinarySearchTree::Iterator::operator++() {
    if (_node == nullptr) {
        return *this;
    }
    
    
    if (_node->right != nullptr) {
        _node = _node->right;
        while (_node->left != nullptr) {
            _node = _node->left;
        }
        return *this;
    }
    
    
    Node* ancestor = _node->parent;
    while (ancestor != nullptr && _node == ancestor->right) {
        _node = ancestor;
        ancestor = ancestor->parent;
    }
    _node = ancestor;
    return *this;
}

BinarySearchTree::Iterator BinarySearchTree::Iterator::operator++(int) {
    Iterator copy = *this;
    ++(*this);
    return copy;
}

BinarySearchTree::Iterator BinarySearchTree::Iterator::operator--() {
    
    if (_node == nullptr) {
        _node = static_cast<Node*>(stored_root_ptr);
        if (_node == nullptr) {
            return *this;
        }
    
        while (_node->right != nullptr) {
            _node = _node->right;
        }
        return *this;
    }
    
    if (_node->left != nullptr) {
        _node = _node->left;
        while (_node->right != nullptr) {
            _node = _node->right;
        }
        return *this;
    }
    

    Node* ancestor = _node->parent;
    while (ancestor != nullptr && _node == ancestor->left) {
        _node = ancestor;
        ancestor = ancestor->parent;
    }
    _node = ancestor;
    return *this;
}

BinarySearchTree::Iterator BinarySearchTree::Iterator::operator--(int) {
    Iterator copy = *this;
    --(*this);
    return copy;
}

bool BinarySearchTree::Iterator::operator==(const Iterator& other) const {
    return (_node == other._node);
}

bool BinarySearchTree::Iterator::operator!=(const Iterator& other) const {
    return (_node != other._node);
}


BinarySearchTree::ConstIterator::ConstIterator(const Node* nodePtr) : _node(nodePtr) {}

const std::pair<Key, Value>& BinarySearchTree::ConstIterator::operator*() const {
    return _node->keyValuePair;
}

const std::pair<Key, Value>* BinarySearchTree::ConstIterator::operator->() const {
    return &_node->keyValuePair;
}

BinarySearchTree::ConstIterator BinarySearchTree::ConstIterator::operator++() {
    if (_node == nullptr) {
        return *this;
    }
    
    if (_node->right != nullptr) {
        _node = _node->right;
        while (_node->left != nullptr) {
            _node = _node->left;
        }
        return *this;
    }
    
    const Node* ancestor = _node->parent;
    while (ancestor != nullptr && _node == ancestor->right) {
        _node = ancestor;
        ancestor = ancestor->parent;
    }
    _node = ancestor;
    return *this;
}

BinarySearchTree::ConstIterator BinarySearchTree::ConstIterator::operator++(int) {
    ConstIterator copy = *this;
    ++(*this);
    return copy;
}

BinarySearchTree::ConstIterator BinarySearchTree::ConstIterator::operator--() {
    if (_node == nullptr) {
        _node = static_cast<const Node*>(stored_root_ptr);
        if (_node == nullptr) {
            return *this;
        }
        while (_node->right != nullptr) {
            _node = _node->right;
        }
        return *this;
    }
    
    if (_node->left != nullptr) {
        _node = _node->left;
        while (_node->right != nullptr) {
            _node = _node->right;
        }
        return *this;
    }
    
    const Node* ancestor = _node->parent;
    while (ancestor != nullptr && _node == ancestor->left) {
        _node = ancestor;
        ancestor = ancestor->parent;
    }
    _node = ancestor;
    return *this;
}

BinarySearchTree::ConstIterator BinarySearchTree::ConstIterator::operator--(int) {
    ConstIterator copy = *this;
    --(*this);
    return copy;
}

bool BinarySearchTree::ConstIterator::operator==(const ConstIterator& other) const {
    return (_node == other._node);
}

bool BinarySearchTree::ConstIterator::operator!=(const ConstIterator& other) const {
    return (_node != other._node);
}
