#ifndef __TEXT_BUFFER_H__
#define __TEXT_BUFFER_H__

#include "main.h"

template <typename T>
class DoublyLinkedList {
    // TODO: may provide some attributes
private:
    struct Node {
        T data;
        Node* next;
        Node* previous;
        Node(T data) : data(data), next(nullptr), previous(nullptr) {}
    };

    Node* head;
    Node* tail;
    int size_;

public:
    DoublyLinkedList();
    ~DoublyLinkedList();

    void insertAtHead(T data);
    void insertAtTail(T data);
    void insertAt(int index, T data);
    void deleteAt(int index);
    T& get(int index) const;
    int indexOf(T item) const;
    bool contains(T item) const;
    int size() const;
    void reverse();
    string toString(string (*convert2str)(T&) = 0) const;
    void clear();
};

class TextBuffer {
private:
    DoublyLinkedList<char> buffer; 
    int cursorPos;

    // TODO: may provide some attributes
    string unsort;

public:
    TextBuffer();
    ~TextBuffer();

    void insert(char c);
    void deleteChar();
    void moveCursorLeft();
    void moveCursorRight();
    void moveCursorTo(int index);
    string getContent() const;
    int getCursorPos() const;
    int findFirstOccurrence(char c) const;
    int* findAllOccurrences(char c, int &count) const;
    void sortAscending();
    void deleteAllOccurrences(char c);
    void undo();
    void redo();
    void printHistory() const {
        historyManager->printHistory();
    }

    void merge(DoublyLinkedList<char>& text, int left, int mid, int right);
    void merge_sort(DoublyLinkedList<char>& text, int left, int right);

public:
    class HistoryManager {
        // TODO: may provide some attributes
        struct List {
            string action;
            int index;
            char c;
            int step;
            List* next;
            List(string action, int index, char c) : action(action), index(index), c(c), next(nullptr) {}
            List(string action, int index, char c, int step) : action(action), index(index), c(c), step(step), next(nullptr) {}
        };
        List* head;
        int count;
    public:
        typedef List* list;

        HistoryManager();
        ~HistoryManager();

        void addAction(const string &actionName, int cursorPos, char c);
        void printHistory() const;
        int size() const;

        void addAction(const string &actionName, int cursorPos, char c, int index);
        void print(List* sublist) const;
        void pop();
        List* peek();
        void clear();
    };
public:
    HistoryManager* historyManager;
    HistoryManager* undo_list;
    HistoryManager* redo_list;
};

#endif // __TEXT_BUFFER_H__

