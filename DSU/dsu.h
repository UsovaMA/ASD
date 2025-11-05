#pragma once

class DSU {
	int* _parent;
	int* _rank;
	int _size;
public:
	DSU(int size);
	void unite(int, int);
	int find(int);
	~DSU();
};