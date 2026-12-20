#include <bits/stdc++.h>
using namespace std;

/*
  Linked list, stack, queue - notes (no problem solutions, just the tools)
  compile: g++ -std=c++17 linkedlist_stack_queue_notes.cpp -o notes

  Quick comparison (n = number of elements)

                      array/vector     linked list
  access a[i]         O(1)             O(n)  (have to walk from head)
  insert/delete mid   O(n)             O(1)  (if you already have the node)
  insert at front     O(n)             O(1)
  search              O(n)             O(n)

  stack  -> last in, first out  (push, pop, top)       all O(1)
  queue  -> first in, first out (push, pop, front)     all O(1)
  deque  -> push/pop at both ends                      all O(1)
*/


/* ================================================================
   PART 1: LINKED LIST
   ================================================================ */

// one node = a value + a pointer to the next node
// the last node points to nullptr
struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

// helpers for testing (on leetcode the list is already given to you)
ListNode* build(vector<int> v) {
    ListNode dummy(0);
    ListNode* tail = &dummy;
    for (int x : v) {
        tail->next = new ListNode(x);
        tail = tail->next;
    }
    return dummy.next;
}

void printList(ListNode* head) {
    while (head) {
        cout << head->val << (head->next ? " -> " : "");
        head = head->next;
    }
    cout << "\n";
}

void listBasics() {
    // make 3 nodes by hand
    ListNode* head = new ListNode(1);
    head->next = new ListNode(2);
    head->next->next = new ListNode(3);        // 1 -> 2 -> 3

    // traversal: keep moving cur until it becomes nullptr. O(n)
    ListNode* cur = head;
    while (cur != nullptr) {
        cout << cur->val << " ";
        cur = cur->next;
    }
    cout << "\n";

    // insert at front: O(1)
    ListNode* n0 = new ListNode(0);
    n0->next = head;                           // new node points to old head
    head = n0;                                 // 0 -> 1 -> 2 -> 3

    // insert at end: walk to the last node first, O(n)
    cur = head;
    while (cur->next) cur = cur->next;         // stop ON the last node (not after it)
    cur->next = new ListNode(4);               // 0 -> 1 -> 2 -> 3 -> 4

    // insert after a given node p: O(1)
    // ListNode* x = new ListNode(9);
    // x->next = p->next;      (do this line first!)
    // p->next = x;

    // delete the node after p: just skip it, O(1)
    // p->next = p->next->next;
    // (call delete on the skipped node if you care about memory, leetcode doesn't)

    // delete the head
    // head = head->next;

    printList(head);
}

/*
  1. DUMMY NODE. Make a fake node before head so you don't need a special
     case when the head changes or gets deleted. Return dummy.next at the end.
       ListNode dummy(0);
       dummy.next = head;

  2. Save cur->next BEFORE you change it, otherwise you lose the rest of the list.
       ListNode* nxt = cur->next;

  3. Check for nullptr before doing cur->next->next. This is the most common crash.
       while (cur && cur->next)      <- order matters, left side is checked first

  4. Draw the boxes and arrows on paper and redo the arrows after every line.

  5. Two pointers on a list:
       slow/fast   -> slow moves 1 step, fast moves 2 steps
                      (fast at the end means slow is at the middle,
                       fast catches slow if there's a cycle)
       gap pointers -> move one pointer k steps ahead first, then move both
                      (when the front one finishes, the back one is k from the end)

  6. A list problem usually = a mix of a few small operations:
       reverse a list, find the middle, merge two lists, cut a list in two.
     Practice each of these on its own, then combine them.

  7. Cycle in a list = same node visited twice. You can also use a set of
     visited pointers (O(n) memory) if you are not asked for O(1) space.
*/


/* ================================================================
   PART 2: STACK
   ================================================================ */

void stackBasics() {
    stack<int> st;
    st.push(1);
    st.push(2);
    st.push(3);                    // top is 3
    cout << st.top() << "\n";      // look at the top, does NOT remove it
    st.pop();                      // removes the top, returns NOTHING
    cout << st.size() << " " << st.empty() << "\n";
}

/*
  Stack notes

  - pop() returns nothing. To use the value: int x = st.top(); st.pop();
  - top() / pop() on an empty stack = undefined behaviour (crash or garbage).
    Always check !st.empty() first.
  - stack<> has no loop and no st[i]. If you need to look inside, use a
    vector (push_back, back, pop_back) or a string as the stack instead.
    This is also often shorter to write.
  - Clearing a stack: while (!st.empty()) st.pop();   or just make a new one.

  When to think "stack"
    - brackets, things that open and close (the latest opened must close first)
    - "undo" / most recent thing first
    - expressions (postfix, calculators)
    - "next greater / next smaller element"  -> monotonic stack
    - anything where recursion could be used (a stack is how recursion works)
*/

/*
  MONOTONIC STACK 

  Keep the stack always increasing or always decreasing. When a new element
  breaks that order, pop elements until the order is fine again. The popping
  is where you find your answer.

  - store INDICES in the stack, you can get the value with a[st.top()]
  - each element is pushed once and popped once, so total O(n) even though
    there is a while loop inside the for loop
  - circular array: loop 2n times and use i % n
  - sentinel trick: add a fake element at the end (like 0 or -1) so the
    stack gets fully emptied
*/


/* ================================================================
   PART 3: QUEUE, DEQUE, PRIORITY QUEUE
   ================================================================ */

void queueBasics() {
    queue<int> q;
    q.push(1);
    q.push(2);
    q.push(3);
    cout << q.front() << " " << q.back() << "\n";   // 1 3  (front = oldest, back = newest)
    q.pop();                                        // removes the FRONT, returns nothing
    cout << q.size() << " " << q.empty() << "\n";   // 2 0
}

void dequeBasics() {
    // deque = a queue you can use from both ends
    deque<int> dq;
    dq.push_back(1);
    dq.push_front(0);              // 0 1
    cout << dq.front() << " " << dq.back() << " " << dq[1] << "\n";   // dq[i] also works
    dq.pop_back();
    dq.pop_front();                // empty again
    // all four operations are O(1)
}

void priorityQueueBasics() {
    // priority queue = always gives you the biggest element first (max heap)
    priority_queue<int> mx;
    mx.push(5); mx.push(1); mx.push(8);
    cout << mx.top() << "\n";      // 8
    mx.pop();                      // push/pop are O(log n), top is O(1)

    // min heap: smallest first
    priority_queue<int, vector<int>, greater<int>> mn;
    mn.push(5); mn.push(1); mn.push(8);
    cout << mn.top() << "\n";      // 1

    // with pairs: compares first, then second (good for (value, index) or (dist, node))
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.push({3, 0}); pq.push({1, 2});
    cout << pq.top().first << " " << pq.top().second << "\n";   // 1 2
}

/*
  Queue notes

  - queue<> has the same rules as stack<>: pop() returns nothing,
    front()/pop() on an empty queue crashes. Check empty() first.
  - no loop over a queue either. To go through it, pop in a while loop,
    or copy it first.
  - need both ends or need to remove from the middle of a window? use deque.
  - need "give me the smallest/largest right now" after many inserts?
    use priority_queue, not a sorted vector.

  When to think "queue"
    - process things in the order they came
    - only the last X seconds / last k items matter (remove old ones from the front)
    - BFS (graphs, trees, grids) - you will use this a lot later

  When to think "deque"
    - sliding window where you need the max/min of the window
      (keep a deque of indices, values going in one direction)
    - anything where you need to pop from both ends

  Cool fact: you can build a queue from 2 stacks and a stack from 1 queue.
  
*/


/* ================================================================
   COMPETITIVE PROGRAMMING TIPS FOR THESE
   ================================================================ */

/*
  1. In contests you almost never write your own linked list. STL gives you
     list<int> (doubly linked), and many "linked list" ideas are easier with
     vector + indices (next[i] array). On leetcode and in interviews you DO
     need the pointer version, so learn both.

  2. Use the STL stack/queue/deque/priority_queue. All push/pop operations
     are O(1) (O(log n) for priority_queue). Don't make your own unless asked.

  3. Don't mix up:
        stack  -> top()      queue -> front() / back()
        deque  -> front() / back()    priority_queue -> top()

  4. Values in a stack/queue can be anything: pair<int,int>, tuple, string...
        stack<pair<int,int>> st;   st.push({val, minSoFar});
     Storing an extra value next to each element is a very common trick.

  5. If a loop does "for each element, pop while something" and it looks
     O(n^2), check whether each element is popped only once. If yes, it is
     really O(n). This is called amortized analysis.

  6. Linked list bugs are usually one of these three:
        - lost the rest of the list (forgot to save next)
        - null pointer crash (cur->next->next without checking)
        - infinite loop (forgot to move cur forward, or made a cycle by mistake)
     When stuck, print the list after every step.

  7. Edge cases to always test:
        empty list / empty stack / empty queue
        one element
        two elements
        all elements the same
        the operation hitting the head or the last node

  8. Recursion and stack: very deep recursion (like 10^5 levels) can crash
     with stack overflow. If n is big, use an explicit stack instead of recursion.

  9. Memory: a list node uses much more memory than an array element
     (value + pointer) and jumps around in memory, so it's slower in practice
     than vector even when the complexity is the same.

 10. Time to think about which structure:
        need a[i] fast                       -> vector
        need to add/remove at both ends      -> deque
        need latest first                    -> stack
        need oldest first                    -> queue
        need smallest/largest first          -> priority_queue
        need to remove from the middle fast  -> linked list (or set)
*/


int main() {
    listBasics();
    stackBasics();
    queueBasics();
    dequeBasics();
    priorityQueueBasics();
    return 0;
}
