#include "forward_list_impl.h"

// your code goes here

ForwardList::ForwardList() = default;

ForwardList::ForwardList(size_t count, int32_t value) {
    for (size_t i{0}; i < count; ++i) {
        PushFront(value);
    }
}

ForwardList::ForwardList(std::initializer_list<int32_t> lst) {
    for (size_t i{0}; i < lst.size(); ++i) {
        int32_t value = *(lst.begin() + (lst.size() - i - 1));
        PushFront(value);
    }
}

ForwardList::ForwardList(const ForwardList& other) {
    Node* last = &head_;
    for (int32_t value : other) {
        Node* cur = new Node(value);
        last->next_ = cur;
        last = last->next_;
        size_++;
    }
}

ForwardList& ForwardList::operator=(const ForwardList& other) {
    if (this == &other)
        return *this;
    ForwardList temp = other;
    std::swap(head_.next_, temp.head_.next_);
    std::swap(size_, temp.size_);
    return *this;
}

size_t ForwardList::Size() const {
    return size_;
}

int32_t ForwardList::Front() const {
    return head_.next_->value_;
}

void ForwardList::PushFront(int32_t value) {
    Node* new_node = new Node(value);
    new_node->next_ = head_.next_;
    head_.next_ = new_node;
    ++size_;
}

void ForwardList::PopFront() {
    if (head_.next_ == nullptr)
        return;
    Node* temp = head_.next_;
    head_.next_ = temp->next_;
    delete temp;
    --size_;
}

void ForwardList::Clear() {
    while (size_ > 0) {
        PopFront();
    }
}

ForwardList::~ForwardList() {
    Clear();
}

ForwardList::Iterator ForwardList::begin() {
    return Iterator(head_.next_);
}

ForwardList::ConstIterator ForwardList::begin() const {
    return ConstIterator(head_.next_);
}

ForwardList::ConstIterator ForwardList::cbegin() const {
    return ConstIterator(head_.next_);
}

ForwardList::Iterator ForwardList::end() {
    return Iterator(nullptr);
}

ForwardList::ConstIterator ForwardList::end() const {
    return ConstIterator(nullptr);
}

ForwardList::ConstIterator ForwardList::cend() const {
    return ConstIterator(nullptr);
}

ForwardList::Iterator ForwardList::before_begin() {
    return Iterator(&head_);
}

ForwardList::ConstIterator ForwardList::before_begin() const {
    return ConstIterator(&head_);
}

ForwardList::ConstIterator ForwardList::cbefore_begin() const {
    return ConstIterator(&head_);
}

void ForwardList::Remove(int32_t value) {
    Node* prev = &head_;
    while (prev->next_ != nullptr) {
        if (prev->next_->value_ == value) {
            Node* temp = prev->next_;
            prev->next_ = temp->next_;
            delete temp;
            --size_;
        } else {
            prev = prev->next_;
        }
    }
}

bool ForwardList::FindByValue(int32_t value) {
    Node* cur = head_.next_;
    while (cur != nullptr) {
        if (cur->value_ == value)
            return true;
        cur = cur->next_;
    }
    return false;
}

void ForwardList::Print(std::ostream& out) {
    Node* cur = head_.next_;
    bool isFirst{true};
    while (cur != nullptr) {
        if (!isFirst)
            out << ' '; 
        out << cur->value_;
        cur = cur->next_;
        isFirst = false;
    }
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other, ConstIterator first,
                            ConstIterator last) {
    if (pos.position_ == nullptr || first.position_ == nullptr || first.position_ == last.position_ ||
        first.position_->next_ == last.position_) {
        return;
    }

    Node* pos_node = &head_;
    while (pos_node != nullptr && pos_node != pos.position_) {
        pos_node = pos_node->next_;
    }
    Node* before_first = &other.head_;
    while (before_first != nullptr && before_first != first.position_) {
        before_first = before_first->next_;
    }

    const Node* last_node = last.position_;

    if (before_first == nullptr || pos_node == nullptr)
        return;

    Node* chunk_tail = before_first;
    size_t count = 0;
    while (chunk_tail->next_ != last_node) {
        chunk_tail = chunk_tail->next_;
        ++count;
    }

    if (pos_node == before_first || pos_node == chunk_tail) {
        return;
    }

    Node* chunk_first = before_first->next_;
    before_first->next_ = chunk_tail->next_;
    chunk_tail->next_ = pos_node->next_;
    pos_node->next_ = chunk_first;

    size_ += count;
    other.size_ -= count;
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other) {
    if (this == &other)
        return;
    SpliceAfter(pos, other, other.cbefore_begin(), other.cend()); 
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other, ConstIterator it) {
    if (it.position_ == nullptr || it.position_->next_ == nullptr)
        return;
    SpliceAfter(pos, other, it, ConstIterator(it.position_->next_->next_)); 
}

