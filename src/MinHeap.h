#pragma once
#include <vector>

struct HeapNode {
    int vertex;
    long long dist;
};

class MinHeap {
private:
    std::vector<HeapNode> heap;
    std::vector<int> pos; // pos[v]: v düğümünün heap dizisindeki indeksi (-1 ise yığında yok)

    void swapNodes(int i, int j);
    void siftUp(int idx);
    void siftDown(int idx);

public:
    MinHeap(int numVertices);
    bool isEmpty() const;
    bool contains(int vertex) const;
    void insert(int vertex, long long dist);
    HeapNode extractMin();
    void decreaseKey(int vertex, long long newDist);
};