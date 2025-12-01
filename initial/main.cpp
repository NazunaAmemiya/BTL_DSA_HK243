#include "RopeTextBuffer.h"

void sample_01() {
    // Test basic Rope construction and empty state
    Rope rope;
    cout << "sample_01: empty=" << rope.empty() << ", length=" << rope.length() << endl;
}

void sample_02() {
    // Test basic Rope insert and toString
    Rope rope;
    rope.insert(0, "Hello");
    cout << "sample_02: " << rope.toString() << ", length=" << rope.length() << endl;
}

void sample_06() {
    // Test RopeTextBuffer delete operation
    RopeTextBuffer tb;
    tb.insert("Hello");
    tb.moveCursorTo(2);
    tb.deleteRange(2);
    cout << "sample_06: " << tb.getContent() << ", cursor=" << tb.getCursorPos() << endl;
}

void test() {
    RopeTextBuffer rtb;
    rtb.insert("A");
    rtb.moveCursorLeft();
    rtb.deleteRange(1);
    cout << rtb.getContent() << " " << rtb.getCursorPos();
}

void sample_08() {
    // Test HistoryManager through RopeTextBuffer
    RopeTextBuffer tb;
    tb.insert("Hi");
    tb.insert("!!");
    tb.moveCursorLeft();
    tb.deleteRange(1);
    cout << "sample_08: " << tb.getContent() << ", cursor=" << tb.getCursorPos() << endl;
    tb.printHistory();
}

int main() {
    // sample_01();
    // sample_02();
    // sample_06();
    // sample_08();

    test();
    return 0;
}