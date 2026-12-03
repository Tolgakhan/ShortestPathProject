#include "MinHeap.h"
#include <utility>

MinHeap::MinHeap(int numVertices) : pos(numVertices, -1) {
    heap.reserve(numVertices);
}

bool MinHeap::isEmpty() const {
    return heap.empty();
}

bool MinHeap::contains(int vertex) const {
    return pos[vertex] != -1;
}

void MinHeap::swapNodes(int i, int j) {
    std::swap(heap[i], heap[j]);
    pos[heap[i].vertex] = i;
    pos[heap[j].vertex] = j;
}

void MinHeap::siftUp(int idx) {
    while (idx > 0) {
        int parent = (idx - 1) / 2;
        if (heap[idx].dist < heap[parent].dist) {
            swapNodes(idx, parent);
            idx = parent;
        } else {
            break;
        }
    }
}

void MinHeap::siftDown(int idx) {
    int n = static_cast<int>(heap.size());
    while (true) {
        int left = 2 * idx + 1;
        int right = 2 * idx + 2;
        int smallest = idx;

        if (left < n && heap[left].dist < heap[smallest].dist) {
            smallest = left;
        }
        if (right < n && heap[right].dist < heap[smallest].dist) {
            smallest = right;
        }

        if (smallest != idx) {
            swapNodes(idx, smallest);
            idx = smallest;
        } else {
            break;
        }
    }
}

void MinHeap::insert(int vertex, long long dist) {
    heap.push_back({vertex, dist});
    int idx = static_cast<int>(heap.size()) - 1;
    pos[vertex] = idx;
    siftUp(idx);
}

HeapNode MinHeap::extractMin() {
    HeapNode minNode = heap[0];
    HeapNode lastNode = heap.back();

    heap[0] = lastNode;
    pos[lastNode.vertex] = 0;
    pos[minNode.vertex] = -1;
    heap.pop_back();

    if (!heap.empty()) {
        siftDown(0);
    }
    return minNode;
}

void MinHeap::decreaseKey(int vertex, long long newDist) {
    int idx = pos[vertex];
    if (idx != -1 && newDist < heap[idx].dist) {
        heap[idx].dist = newDist;
        siftUp(idx);
    }
}