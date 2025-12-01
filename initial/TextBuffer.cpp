#include "TextBuffer.h"

// ----------------- DoublyLinkedList -----------------
// DONE: O(1)
template <typename T>
DoublyLinkedList<T>::DoublyLinkedList() {
    // TODO
    this->size_ = 0;
    this->head = nullptr;
    this->tail = nullptr;
}
// DONE: O(n)
template <typename T>
DoublyLinkedList<T>::~DoublyLinkedList() {
    // TODO
    Node* current = head;
    while(current) {
        Node* temp = current->next;
        delete current;
        current = temp;
    }
    head = tail = nullptr;
}

// TODO: implement other methods of DoublyLinkedList
// DONE: O(1)
template <typename T>
void DoublyLinkedList<T>::insertAtHead(T data) {
    Node* temp = new Node(data);
    if(head == nullptr) head = tail = temp;
    else {
        temp->next = head;
        head->previous = temp;
        head = temp;
    }
    ++size_;
}
// DONE: O(1)
template <typename T>
void DoublyLinkedList<T>::insertAtTail(T data) {
    Node* temp = new Node(data);
    if(tail == nullptr) head = tail = temp;
    else {
        tail->next = temp;
        temp->previous = tail;
        tail = temp;
    }
    ++size_;
}
// DONE: O(n)
template <typename T>
void DoublyLinkedList<T>::insertAt(int index, T data) {
    if(index < 0 || index > size_) throw out_of_range("Index is invalid!");
    if(index == 0) this->insertAtHead(data);
    else if(index == size_) this->insertAtTail(data);
    else {
        Node* temp = new Node(data);
        Node* current = head;

        for(int i = 0 ; i < index ; i++) {
            current = current->next;
        }

        temp->previous = current->previous;
        temp->next = current;
        current->previous->next = temp;
        current->previous = temp;

        ++size_;
    }
}
// DONE: O(n)
template <typename T>
void DoublyLinkedList<T>::deleteAt(int index) {
    if(index < 0 || index >= size_) throw out_of_range("Index is invalid!");
    if(index == 0) {
        Node* temp = head;
        head = head->next;
        if(head) head->previous = nullptr;
        temp->next = nullptr;
        delete temp;
        --size_;
    }
    else if(index == size_ - 1) {
        Node* temp = tail;
        tail = tail->previous;
        temp->previous->next = nullptr;
        temp->previous = nullptr;
        delete temp;
        --size_;
    }
    else {
        Node* current = head;
        for(int i = 0 ; i < index ; i++) current = current->next;
        current->next->previous = current->previous;
        current->previous->next = current->next;
        delete current;
        --size_;
    }
}
// DONE: O(n)
template <typename T>
T& DoublyLinkedList<T>::get(int index) const {
    if(index < 0 || index >= size_) throw out_of_range("Index is invalid!");
    Node* current = head;
    for(int i = 0 ; i < index ; i++) current = current->next;
    return current->data;
}
// DONE: O(n)
template <typename T>
int DoublyLinkedList<T>::indexOf(T item) const {
    int result = -1;
    Node* current = head;
    for(int i = 0 ; i < size_ ; i++) {
        if(current->data == item) {
            result = i;
            break;
        }
        else current = current->next;
    }
    return result;
}
// DONE: O(n)
template <typename T>
bool DoublyLinkedList<T>::contains(T item) const {
    int find = this->indexOf(item);
    return (find != -1);
}
// DONE: O(1)
template <typename T>
int DoublyLinkedList<T>::size() const {
    return this->size_;
}
// DONE: O(n)
template <typename T>
void DoublyLinkedList<T>::reverse() {
    Node* cur = head;
    Node* current = head;
    Node* temp = nullptr;

    if(size_ <= 1) return;

    while(current) {
        temp = current->previous;
        current->previous = current->next;
        current->next = temp;
        current = current->previous;
    }

    if(temp != nullptr) {
        head = temp->previous;
    }
    
    tail = cur;
}
// DONE: O(n)
template <typename T>
string DoublyLinkedList<T>::toString(string (*convert2str)(T&)) const {
    stringstream str;
    Node* current = head;
    if(current == nullptr) return "[]";
    str << "[";
    while(current) {
        if(convert2str) str << convert2str(current->data);
        else str << current->data;

        if(current->next) str << ", ";
        current = current->next;
    }
    str << "]";

    return str.str();
}
// DONE: O(n)
template <typename T>
void DoublyLinkedList<T>::clear() {
    Node* current = head;
    while(current) {
        Node* temp = current->next;
        delete current;
        current = temp;
    }
    head = tail = nullptr;
    this->size_ = 0;
}

// ----------------- TextBuffer -----------------
// DONE: O(1)
TextBuffer::TextBuffer() {
    // TODO
    this->cursorPos = 0;
    this->historyManager = new HistoryManager();
    this->undo_list = new HistoryManager();
    this->redo_list = new HistoryManager();
}
// DONE: O(n)
TextBuffer::~TextBuffer() {
    // TODO
    historyManager->clear();
    undo_list->clear();
    redo_list->clear();
}

// TODO: implement other methods of TextBuffer
// DONE: O(n)
void TextBuffer::insert(char c) {
    if(cursorPos >= 0 && cursorPos <= buffer.size()) {
        historyManager->addAction("insert",cursorPos,c); // O(1)
        if(redo_list->size() != 0) redo_list->clear(); // O(1*n)
        undo_list->addAction("insert",cursorPos,c); // O(1)
    }
    buffer.insertAt(cursorPos,c); // O(n)
    cursorPos++; // O(1)
}
// DONE: O(n)
void TextBuffer::deleteChar() {
    if(cursorPos > 0 && cursorPos <= buffer.size()) {
        historyManager->addAction("delete",cursorPos,buffer.get(cursorPos - 1)); // O(1*n)
        if(redo_list->size() != 0) redo_list->clear(); // O(n)
        undo_list->addAction("delete",cursorPos,buffer.get(cursorPos - 1)); // O(1*n)
    }
    buffer.deleteAt(cursorPos - 1); // O(n)
    cursorPos--; // O(1)
}
// DONE: O(1)
void TextBuffer::moveCursorLeft() {
    if(cursorPos == 0) throw cursor_error();
    else {
        historyManager->addAction("move",cursorPos,'L');
        undo_list->addAction("move",cursorPos,'L');
        cursorPos--;
    }
}
// DONE: O(1)
void TextBuffer::moveCursorRight() {
    if(cursorPos == buffer.size()) throw cursor_error();
    else {
        historyManager->addAction("move",cursorPos,'R');
        undo_list->addAction("move",cursorPos,'R');
        cursorPos++;
    }
}
// DONE: O(1)
void TextBuffer::moveCursorTo(int index) {
    if(index < 0 || index > buffer.size()) throw out_of_range("Index is invalid!");
    else {
        historyManager->addAction("move",cursorPos,'J');
        undo_list->addAction("move",cursorPos,'J',index);
        cursorPos = index;
    }
}
// DONE: O(n)
string TextBuffer::getContent() const {
    stringstream str;
    string content = buffer.toString();
    for(int i = 0 ; i < content.size() ; i++) {
        if(content[i] != '[' && content[i] != ']' && content[i] != ',' && content[i] != ' ') str << content[i];
    }
    return str.str();
}
// DONE: O(1)
int TextBuffer::getCursorPos() const {
    return cursorPos;
}
// DONE: O(n)
int TextBuffer::findFirstOccurrence(char c) const {
    return this->buffer.indexOf(c);
}
// DONE: O(n)
int* TextBuffer::findAllOccurrences(char c, int& count) const {
    int num = 0;
    count = 0;
    string content = this->getContent();
    for(int i = 0 ; i < buffer.size() ; i++) {
        if(content[i] == c) count++;
    }
    if(count == 0) return nullptr;
    int* arr = new int[count];
    for(int i = 0 ; i < buffer.size() ; i++) {
        if(content[i] == c) {
            arr[num] = i;
            num++;
        }
    }
    return arr;
}
// DONE: O(nlogn)
void TextBuffer::sortAscending() {
    this->historyManager->addAction("sort",cursorPos,'\0');
    this->undo_list->addAction("sort",cursorPos,'\0');
    unsort = this->getContent();
    this->merge_sort(buffer,0,buffer.size() - 1);
    cursorPos = 0;
}
// DONE: O(n)
void TextBuffer::deleteAllOccurrences(char c) {
    int count = 0;
    int* index = this->findAllOccurrences(c,count); // O(n)
    if(count == 0) return;
    string content = this->getContent(); // O(n)
    buffer.clear(); // O(n)
    for(int i = 0 ; i < content.size() ; i++) {
        if(content[i] != c) buffer.insertAtTail(content[i]); // O(n*1)
    }
    cursorPos = 0;
    delete[] index;
}
// DONE: O(n)
void TextBuffer::undo() {
    TextBuffer::HistoryManager::list temp = undo_list->peek();

    if(temp == nullptr) return;

    if(temp->action == "insert") {
        buffer.deleteAt(temp->index);
        cursorPos--;
    }
    else if(temp->action == "delete") {
        buffer.insertAt(temp->index - 1,temp->c);
        cursorPos++;
    }
    else if(temp->action == "sort") {
        string clone = this->getContent();
        buffer.clear();
        for(int i = 0 ; i < unsort.size() ; i++) buffer.insertAtTail(unsort[i]);
        cursorPos = temp->index;
        unsort = clone;
    }
    else if(temp->action == "move") cursorPos = temp->index;

    undo_list->pop();
    if(temp->action == "move" && temp->c == 'J') redo_list->addAction(temp->action,temp->index,temp->c,temp->step);
    else redo_list->addAction(temp->action,temp->index,temp->c);
}
// DONE: O(n)
void TextBuffer::redo() {
    TextBuffer::HistoryManager::list temp = redo_list->peek();

    if(temp == nullptr) return;

    if(temp->action == "insert") {
        buffer.insertAt(temp->index,temp->c);
        cursorPos = temp->index + 1;
    }
    else if(temp->action == "delete") {
        buffer.deleteAt(temp->index - 1);
        cursorPos = temp->index - 1;
    }
    else if(temp->action == "sort") {
        string clone = this->getContent();
        buffer.clear();
        for(int i = 0 ; i < unsort.size() ; i++) buffer.insertAtTail(unsort[i]);
        cursorPos = 0;
        unsort = clone;
    }
    else if(temp->action == "move") {
        if(temp->c == 'L') cursorPos = temp->index - 1;
        else if(temp->c == 'R') cursorPos = temp->index + 1;
        else if(temp->c == 'J') {
            cursorPos = temp->step;
        }
    }

    redo_list->pop();
    if(temp->action == "move" && temp->c == 'J') undo_list->addAction(temp->action,temp->index,temp->c,cursorPos);
    else undo_list->addAction(temp->action,temp->index,temp->c);
}

// Other function
void TextBuffer::merge(DoublyLinkedList<char>& text, int left, int mid, int right) {
    int a = mid - left + 1;
    int b = right - mid;
    double L[a], R[b];

    for(int i = 0 ; i < a ; i++) {
        L[i] = text.get(left + i);
        if(L[i] >= 65 && L[i] <= 90) L[i] += 31.5;
    }
    for(int i = 0 ; i < b ; i++) {
        R[i] = text.get(mid + 1 + i);
        if(R[i] >= 65 && R[i] <= 90) R[i] += 31.5;
    }

    int i = 0;
    int j = 0;
    int k = left;

    while(i < a && j < b) {
        text.deleteAt(k);
        if(L[i] <= R[j]) {
            if(L[i] == round(L[i])) text.insertAt(k,L[i]);
            else text.insertAt(k,L[i] - 31.5);
            i++;
            k++;
        }
        else {
            if(R[j] == round(R[j])) text.insertAt(k,R[j]);
            else text.insertAt(k,R[j] - 31.5);
            j++;
            k++;
        }
    }

    while(i < a) {
        text.deleteAt(k);
        if(L[i] == round(L[i])) text.insertAt(k,L[i]);
        else text.insertAt(k,L[i] - 31.5);
        i++;
        k++;
    }

    while(j < b) {
        text.deleteAt(k);
        if(R[j] == round(R[j])) text.insertAt(k,R[j]);
        else text.insertAt(k,R[j] - 31.5);
        j++;
        k++;
    }
}

void TextBuffer::merge_sort(DoublyLinkedList<char>& text, int left, int right) {
    if(left >= right) return;
    int mid = left + (right - left) / 2;
    merge_sort(text,left,mid);
    merge_sort(text,mid + 1,right);
    merge(text,left,mid,right);
}

// ----------------- HistoryManager -----------------
TextBuffer::HistoryManager::HistoryManager() {
    // TODO
    this->head = nullptr;
    this->count = 0;
}

TextBuffer::HistoryManager::~HistoryManager() {
    // TODO
    List* current = head;
    while(current) {
        List* temp = current;
        current = current->next;
        delete temp;
    }
    head = nullptr;
}

//TODO: implement other methods of HistoryManager
// DONE: O(1)
void TextBuffer::HistoryManager::addAction(const string &actionName, int cursorPos, char c) {
    List* temp = new List(actionName,cursorPos,c);
    if(head == nullptr) head = temp;
    else {
        temp->next = head;
        head = temp;
    }
    count++;
}
// DONE: O(n)
void TextBuffer::HistoryManager::printHistory() const {
    cout << '[';
    print(head);
    cout << ']';
}
// DONE: O(1)
int TextBuffer::HistoryManager::size() const {
    return this->count;
}
// DONE: O(1)
void TextBuffer::HistoryManager::addAction(const string &actionName, int cursorPos, char c, int index) {
    List* temp = new List(actionName,cursorPos,c,index);
    if(head == nullptr) head = temp;
    else {
        temp->next = head;
        head = temp;
    }
    count++;
}
// DONE: O(n)
void TextBuffer::HistoryManager::print(TextBuffer::HistoryManager::list sublist) const {
    if(sublist) {
        print(sublist->next);
        cout << "(" << sublist->action << ", " << sublist->index << ", " << sublist->c << ")";
        if(sublist != head) cout << ", ";
    }
}

// DONE: O(1)
void TextBuffer::HistoryManager::pop() {
    List* temp = head;
    head = temp->next;
    temp->next = nullptr;
    count--;
}
// DONE: O(1)
TextBuffer::HistoryManager::List* TextBuffer::HistoryManager::peek() {
    return head;
}
// DONE: O(n)
void TextBuffer::HistoryManager::clear() {
    List* current = head;
    while(current) {
        List* temp = current;
        current = current->next;
        delete temp;
    }
    head = nullptr;
    count = 0;
}

// Explicit template instantiation for char, string, int, double, float, and Point
template class DoublyLinkedList<char>;
template class DoublyLinkedList<string>;
template class DoublyLinkedList<int>;
template class DoublyLinkedList<double>;
template class DoublyLinkedList<float>;
template class DoublyLinkedList<Point>;