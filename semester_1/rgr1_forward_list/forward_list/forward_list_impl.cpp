#include "forward_list_impl.h"
#include <utility>
#include <stdexcept>

using Iterator = ForwardList::Iterator;
using ConstIterator = ForwardList::ConstIterator;

Iterator ForwardList::begin() {
    return Iterator(head_->next_);
}

Iterator ForwardList::end() {
    return Iterator(nullptr);
}

ConstIterator ForwardList::begin() const {
    return ConstIterator(head_->next_);
}

ConstIterator ForwardList::end() const {
    return ConstIterator(nullptr);
}

ConstIterator ForwardList::cbegin() const {
    return ConstIterator(head_->next_);
}

ConstIterator ForwardList::cend() const {
    return ConstIterator(nullptr);
}

Iterator ForwardList::before_begin() {
    return Iterator(head_);
}

ConstIterator ForwardList::before_begin() const {
    return ConstIterator(head_);
}

ConstIterator ForwardList::cbefore_begin() const {
    return ConstIterator(head_);
}

ForwardList::ForwardList() : size_(0) {
    head_ = new Node(0);
};

ForwardList::ForwardList(const ForwardList& other) {  // TODO
    size_ = other.size_;
    head_ = new Node(0);
    Node* ptr = other.head_->next_;
    Node* tail = head_;

    while (ptr != nullptr) {
        tail->next_ = new Node(ptr->value_);
        tail = tail->next_;
        ptr = ptr->next_;
    }
}

ForwardList::ForwardList(size_t count, int32_t value) {
    head_ = new Node(0);
    while (count--)
        PushFront(value);
}

ForwardList::ForwardList(std::initializer_list<int32_t> init_list) {
    head_ = new Node(0);
    for (auto it = init_list.end(); it != init_list.begin();) {
        --it;
        PushFront(*it);
    }
}

ForwardList& ForwardList::operator=(ForwardList other) {
    Swap(other);
    return *this;
}

ForwardList::~ForwardList() {
    Clear();
    delete head_;
};

void ForwardList::PushFront(int32_t value) {
    Node* current = new Node(value, head_->next_);
    head_->next_ = current;
    size_++;
}

void ForwardList::PopFront() {
    if (size_ == 0)
        throw std::out_of_range("PopFront");
    Node* current = head_->next_;
    head_->next_ = current->next_;
    delete current;
    size_--;
}

void ForwardList::Remove(int32_t value) {
    Node* ptr = head_;
    while (ptr->next_ != nullptr) {
        if (ptr->next_->value_ == value) {
            removeNextNode(ptr);
            size_--;
        } else
            ptr = ptr->next_;
    }
}

void ForwardList::Clear() {
    Node* ptr = head_->next_;
    while (ptr != nullptr) {
        Node* tmp = ptr;
        ptr = ptr->next_;
        delete tmp;
    }
    head_->next_ = nullptr;
    size_ = 0;
}

bool ForwardList::FindByValue(int32_t value) {
    for (Node* ptr = head_->next_; ptr != nullptr; ptr = ptr->next_)
        if (ptr->value_ == value)
            return true;
    return false;
}

void ForwardList::Print(std::ostream& out) {
    bool flag = true;
    for (Node* ptr = head_->next_; ptr != nullptr; ptr = ptr->next_) {
        if (flag)
            flag = false;
        else
            out << ' ';
        out << ptr->value_;
    }
}

int32_t ForwardList::Front() const {
    if (head_->next_ == nullptr)
        throw std::out_of_range("Front");
    return head_->next_->value_;
}

size_t ForwardList::Size() const {
    return size_;
}

void ForwardList::Swap(ForwardList& other) {
    std::swap(head_, other.head_);
    std::swap(size_, other.size_);
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other) {
    if (other.size_ == 0 || this == &other)
        return;
    Node* ptr = pos.position_;
    Node* tmp = ptr->next_;

    ptr->next_ = other.head_->next_;
    other.getLastNode()->next_ = tmp;
    size_ += other.size_;

    other.head_->next_ = nullptr;
    other.size_ = 0;
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other, ConstIterator it) {
    Node* target = it.position_->next_;
    if (target == nullptr)
        return;
    if (this == &other && (pos.position_ == it.position_ || pos.position_ == target))
        return;
    it.position_->next_ = target->next_;

    Node* ptr = pos.position_;
    Node* tmp = ptr->next_;
    ptr->next_ = target;
    target->next_ = tmp;

    if (this != &other) {
        size_++;
        other.size_--;
    }
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other, ConstIterator first,
                              ConstIterator last) {
    if (first == last)
        throw std::invalid_argument("SpliceAfter(5)");
    Node* targetBegin = first.position_->next_;
    Node* targetEnd = targetBegin;
    size_t cnt = 1;
    while (targetEnd->next_ != last.position_) {
        cnt++;
        targetEnd = targetEnd->next_;
    }
    first.position_->next_ = last.position_;

    Node* ptr = pos.position_;
    Node* tmp = ptr->next_;
    ptr->next_ = targetBegin;
    targetEnd->next_ = tmp;

    if (this != &other) {
        size_ += cnt;
        other.size_ -= cnt;
    }
}

ForwardList::Node* ForwardList::getLastNode() const {
    Node* ptr = head_;
    for (size_t i = 0; i < size_; i++)
        ptr = ptr->next_;
    return ptr;
}

void ForwardList::removeNextNode(Node* now) {
    if (now == nullptr)
        return;
    if (now->next_ == nullptr)
        return;

    Node* last = now->next_->next_;
    delete now->next_;
    now->next_ = last;
}