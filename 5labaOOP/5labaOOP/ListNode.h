#pragma once


#ifndef LISTNODE_H
#define LISTNODE_H

template <class T>
class ListNode {
public:
    T data_;
    ListNode<T>* next_;

    ListNode(const T& data)
        : data_(data), next_(nullptr) {
    }
};

#endif
