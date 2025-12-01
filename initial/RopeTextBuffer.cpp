#include "RopeTextBuffer.h"

// ----------------- Rope -----------------
Rope::Rope() {
    // TODO
    root = nullptr;
}

Rope::~Rope() {
    // TODO
    destroy(root);
}

// TODO: implement other methods of Rope
// PRIVATE METHOD
Rope::Node::Node(const std::string& s) {
    data = s;
    weight = (int)s.length();
    left = right = nullptr;
    height = 1;
    balance = EH;
}

Rope::Node::Node()
{
    left = nullptr;
    right = nullptr;
    data = "";
    weight = 0;
    height = 1;
    balance = EH;
}

bool Rope::Node::isLeaf() const
{
    return ((this->left == nullptr) && (this->right == nullptr));
}

int Rope::height(Node* node) const
{
    if(node == nullptr) return 0;
    return node->height;
}

int Rope::getTotalLength(Node* node) const
{
    if(node == nullptr) return 0;
    if(node->isLeaf()) return node->weight;
    return node->weight + getTotalLength(node->right);
}

void Rope::update(Node* node)
{
    if(node == nullptr) return;

    if(node->isLeaf()) {
        node->height = 1;
        node->weight = node->data.length();
        node->balance = Node::BalanceFactor::EH;
    }
    else {
        int left = height(node->left);
        int right = height(node->right);
        node->height = 1 + max(left,right);

        node->balance = ((left > right) ? Node::BalanceFactor::LH : ((left < right) ? Node::BalanceFactor::RH : Node::BalanceFactor::EH));

        node->weight = getTotalLength(node->left);
    }
}

Rope::Node* Rope::rotateLeft(Node* x)
{
    if(x == nullptr) return nullptr;

    Rope::Node* temp = x->right;
    x->right = temp->left;
    temp->left = x;
    
    update(x);
    update(temp);

    return temp;
}

Rope::Node* Rope::rotateRight(Node* y)
{
    if(y == nullptr) return nullptr;

    Rope::Node* temp = y->left;
    y->left = temp->right;
    temp->right = y;
    
    update(y);
    update(temp);

    return temp;
}

Rope::Node* Rope::rebalance(Node* node)
{
    if(node == nullptr) return nullptr;
    update(node);
    int balance = height(node->left) - height(node->right);
    if(balance > 1) {
        if(height(node->left->left) >= height(node->left->right)) return rotateRight(node);
        else {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
    }
    else if(balance < - 1) {
        if(height(node->right->right) >= height(node->right->left)) return rotateLeft(node);
        else {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }
    }

    return node;
}

void Rope::split(Node* node, int index, Node*& outLeft, Node*& outRight)
{
    if(node == nullptr) {
        outLeft = outRight = nullptr;
        return;
    }

    int length = getTotalLength(node);

    if(index == 0) {
        outLeft = nullptr;
        outRight = node;
        return;
    }

    if(index == length) {
        outLeft = node;
        outRight = nullptr;
        return;
    }

    if(node->isLeaf()) {
        outLeft = new Node(node->data.substr(0,index));
        outRight = new Node(node->data.substr(index));
        return;
    }

    if(index < node->weight) {
        Node* new_left = nullptr;
        Node* new_right = nullptr;
        split(node->left,index,new_left,new_right);
        outLeft = new_left;
        outRight = concatNodes(new_right,node->right);
    }
    else {
        Node* new_left = nullptr;
        Node* new_right = nullptr;
        split(node->right,index - node->weight,new_left,new_right);
        outLeft = concatNodes(node->left,new_left);
        outRight = new_right;
    }

}

Rope::Node* Rope::concatNodes(Node* left, Node* right)
{
    if(left == nullptr) return right;
    if(right == nullptr) return left;
    Rope::Node* temp = new Rope::Node();
    temp->left = left;
    temp->right = right;
    update(temp);
    return rebalance(temp);
}

char Rope::charAt(Node* node, int index) const
{
    if(node == nullptr) return '\0';
    if(node->isLeaf()) return node->data[index];
    if(index < node->weight) return charAt(node->left,index);
    return charAt(node->right, index - node->weight); 
}

string Rope::toString(Node* node) const
{
    if(node == nullptr) return "";
    if(node->isLeaf()) return node->data;
    return toString(node->left) + toString(node->right);
}

void Rope::destroy(Node*& node)
{
    if(node == nullptr) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
    node = nullptr;
}

// PUBLIC METHOD
int Rope::length() const
{
    return getTotalLength(root);
}

bool Rope::empty() const
{
    return this->length() == 0;
}

char Rope::charAt(int index) const
{
    if(index < 0 || index >= this->length()) throw out_of_range("Index is invalid!");
    return charAt(root,index);
}

string Rope::substring(int start, int length) const
{
    if(start < 0 || start >= this->length()) throw out_of_range("Index is invalid!");
    if(this->length() - start < length || length < 0) throw out_of_range("Length is invalid!");
    string content = toString(root);
    return content.substr(start,length);
}

void Rope::insert(int index, const string& s)
{
    if(index < 0 || index > this->length()) throw out_of_range("Index is invalid!");
    if(s.length() == 0) return;

    Rope::Node* L = nullptr;
    Rope::Node* R = nullptr;
    Rope::Node* M = nullptr;

    split(root,index,L,R);
    for(int i = 0 ; i < s.length() ; i += CHUNK_SIZE) {
        Rope::Node* leaf = new Node(s.substr(i,CHUNK_SIZE));
        if(M == nullptr) M = leaf;
        else M = concatNodes(M,leaf);
    }

    root = concatNodes(concatNodes(L,M),R);
}

void Rope::deleteRange(int start, int length)
{
    if(start < 0 || start >= this->length()) throw out_of_range("Index is invalid!");
    if(start + length > this->length() || length < 0) throw out_of_range("Length is invalid!");
    if(length == 0) return;
    else {
        Rope::Node* L = nullptr;
        Rope::Node* T = nullptr;
        Rope::Node* M = nullptr;
        Rope::Node* R = nullptr;
        split(root,start,L,T);
        split(T,length,M,R);
        destroy(M);
        root = concatNodes(L,R);
    }
}

string Rope::toString() const
{
    return toString(root);
}

// ----------------- RopeTextBuffer -----------------
RopeTextBuffer::RopeTextBuffer() {
    // TODO
    cursorPos = 0;
    history = new HistoryManager();
}

RopeTextBuffer::~RopeTextBuffer() {
    // TODO
    delete history;
}

// TODO: implement other methods of TextBuffer
void RopeTextBuffer::insert(const string& s)
{
    int before = cursorPos;
    rope.insert(cursorPos,s);
    cursorPos += s.length();
    history->addAction({"insert",before, cursorPos, s});
}

void RopeTextBuffer::deleteRange(int length) 
{
    if(length < 0 || length > rope.length() - cursorPos) throw out_of_range("Length is invalid!");
    int before = cursorPos;
    string deleted = rope.substring(cursorPos,length);
    rope.deleteRange(cursorPos,length);
    history->addAction({"delete",before,cursorPos,deleted});
}

void RopeTextBuffer::replace(int length, const string& s)
{
    if(length < 0 || length > rope.length() - cursorPos) throw out_of_range("Length is invalid!");
    int before = cursorPos;
    string replaced = rope.substring(cursorPos,length);
    rope.deleteRange(cursorPos,length);
    rope.insert(cursorPos,s);
    cursorPos += s.length();
    history->addAction({"replace",before,cursorPos,replaced});
    history->set_replace(s);
}

void RopeTextBuffer::moveCursorTo(int index)
{
    if(index < 0 || index > rope.length()) throw out_of_range("Index is invalid!");
    int before = cursorPos;
    cursorPos = index;
    history->addAction({"move",before,cursorPos,"J"});
}

void RopeTextBuffer::moveCursorLeft()
{
    if(cursorPos == 0) throw cursor_error();
    int before = cursorPos;
    cursorPos--;
    history->addAction({"move",before,cursorPos,"L"});
}

void RopeTextBuffer::moveCursorRight()
{
    if(cursorPos == rope.length()) throw cursor_error();
    int before = cursorPos;
    cursorPos++;
    history->addAction({"move",before,cursorPos,"R"});
}

int RopeTextBuffer::getCursorPos() const
{
    return cursorPos;
}

string RopeTextBuffer::getContent() const
{
    return rope.toString();
}

int RopeTextBuffer::findFirst(char c) const
{
    int index = -1;
    string content = rope.toString();
    for(int i = 0 ; i < content.length() ; i++) {
        if(content[i] == c) {
            index = i;
            break;
        }
    }
    return index;
}

int* RopeTextBuffer::findAll(char c) const
{
    string content = rope.toString();
    int index = 0;
    int count = 0;
    for(int i = 0 ; i < content.length() ; i++) {
        if(content[i] == c) count++;
    }
    if(count == 0) return nullptr;
    int* list = new int[count];
    for(int i = 0 ; i < content.length() ; i++) {
        if(content[i] == c) {
            list[index] = i;
            index++;
        }
    }
    return list;
}

void RopeTextBuffer::undo()
{
    if(!history->canUndo()) return;
    RopeTextBuffer::HistoryManager::Action action = history->get_undo();

    if(action.actionName == "insert") {
        rope.deleteRange(action.cursorBefore,action.data.length());
        cursorPos = action.cursorBefore;
    }
    else if(action.actionName == "delete") {
        rope.insert(action.cursorBefore,action.data);
        cursorPos = action.cursorBefore;
    }
    else if(action.actionName == "replace") {
        rope.deleteRange(action.cursorBefore,history->get_replace().length());
        rope.insert(action.cursorBefore,action.data);
        cursorPos = action.cursorBefore;
    }
    else if(action.actionName == "move") {
        cursorPos = action.cursorBefore;
    }
}

void RopeTextBuffer::redo()
{
    if(!history->canRedo()) return;
    RopeTextBuffer::HistoryManager::Action action = history->get_redo();

    if(action.actionName == "insert") {
        rope.insert(action.cursorBefore,action.data);
        cursorPos = action.cursorAfter;
    }
    else if(action.actionName == "delete") {
        rope.deleteRange(action.cursorBefore,action.data.length());
        cursorPos = action.cursorBefore;
    }
    else if(action.actionName == "replace") {
        rope.deleteRange(action.cursorBefore,action.data.length());
        rope.insert(action.cursorBefore, history->get_replace());
        cursorPos = action.cursorAfter;
    }
    else if(action.actionName == "move") cursorPos = action.cursorAfter;
}

void RopeTextBuffer::printHistory() const
{
    history->printHistory();
}

void RopeTextBuffer::clear()
{
    rope.deleteRange(0,rope.length());
    cursorPos = 0;
}

// ----------------- HistoryManager -----------------
RopeTextBuffer::HistoryManager::HistoryManager() {
    // TODO
    head = nullptr;
    tail = nullptr;
    current = nullptr;
    replace = "";
}

RopeTextBuffer::HistoryManager::~HistoryManager() {
    // TODO
    clear();
}

void RopeTextBuffer::HistoryManager::addAction(const Action& a)
{
    if(current && current != tail) {
        List* temp = current->next;
        while(temp) {
            List* p = temp;
            temp = temp->next;
            delete p;
        }
        current->next = nullptr;
        tail = current;
    }

    List* element = new List(a);
    if(head == nullptr) head = tail = element;
    else {
        tail->next = element;
        element->previous = tail;
        tail = element;
    }
    current = tail;
}

bool RopeTextBuffer::HistoryManager::canUndo() const
{
    return current != nullptr;
}

bool RopeTextBuffer::HistoryManager::canRedo() const
{
    if(current == nullptr) return head != nullptr;
    return current->next != nullptr;
}

void RopeTextBuffer::HistoryManager::printHistory() const
{
    List* temp = head;
    stringstream ss;
    ss << "[";
    while(temp) {
        ss << "("
           << temp->action.actionName << ", "
           << temp->action.cursorBefore << ", "
           << temp->action.cursorAfter << ", "
           << temp->action.data
           << ")";
    
        if(temp->next != nullptr) ss << ", ";
        temp = temp->next;
    }
    ss << "]";
    cout << ss.str();
}

void RopeTextBuffer::HistoryManager::clear()
{
    List* temp = head;
    while(temp) {
        List* p = temp;
        temp = temp->next;
        delete p;
    }
    head = nullptr;
    tail = nullptr;
    current = nullptr;
}

RopeTextBuffer::HistoryManager::Action RopeTextBuffer::HistoryManager::get_undo()
{

    Action action = current->action;
    current = current->previous;
    return action;
}

RopeTextBuffer::HistoryManager::Action RopeTextBuffer::HistoryManager::get_redo()
{
    current = current->next;
    return current->action;
}

void RopeTextBuffer::HistoryManager::set_replace(string str)
{
    this->replace = str;
}

string RopeTextBuffer::HistoryManager::get_replace() const
{
    return replace;
}

//TODO: implement other methods of HistoryManager
