#include"dsu.h"

#include<stdexcept>

DSU::DSU(int size) : _size(size) {
	_parent = new int[size];
	_rank = new int[size];
	for (int i = 0; i < size; i++) {
		_parent[i] = i;
		_rank[i] = 0;
	}
}

DSU::~DSU() {
	delete[] _parent;
	delete[] _rank;
}

int DSU::find(int x) {
	if (_parent[x] == x)
		return x;
	else {
		int tmp = find(_parent[x]);
		_parent[x] = tmp;
		return tmp;
	}
}

void DSU::unite(int x1, int x2) {
	if (x1 != x2) {
		int rank1 = _rank[find(x1)];
		int rank2 = _rank[find(x2)];
		if (rank1 < rank2) {
			_parent[x1] = find(x2);
		}
		else {
			_parent[x2] = find(x1);
			if (rank1 == rank2) {
				_rank[x1]++;
			}
		}
	}
	else
		throw std::logic_error("Can unite element with themself");
}