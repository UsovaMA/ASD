#pragma once
#include <ostream>
#include <iostream>
#include <initializer_list>
#include <stdexcept>

using namespace std;

template <class T>
struct Node {
    T val;
    Node<T>* next;
    Node<T>* prev;
    Node(T val_, Node<T>* next_ = nullptr, Node<T>* prev_ = nullptr)
        : val(val_), next(next_), prev(prev_) {}
};

template <class T>
class List {
    Node<T>* _head, * _tail;
    int _count;
public:
    //Конструктор по умолчанию
    List() : _head(nullptr), _tail(nullptr), _count(0) {}

    //Конструктор копирования
    List(const List& other);

    //Деструктор
    ~List();

    //Оператор присваивания
    List& operator=(const List& other);

    //Удаление первого элемента
    void pop_front() noexcept;

    //Добавление элемента в начало
    void push_front(const T& val) noexcept;

    //Удаление последнего элемента
    void pop_back() noexcept;

    //Добавление элемента в конец
    void push_back(const T& val) noexcept;

    //Удаление элемента по позиции
    void erase(int pos);

    //Вставка элемента по позиции
    void insert(int pos, const T& val);

    //Удаление элемента по узлу
    void erase(Node<T>* node);

    //Вставка элемента после узла
    void insert(Node<T>* node, const T& val);

    //Проверка на пустоту
    bool is_empty();

    //Получение размера списка
    int size() const;

    //Получение первого элемента
    T& front();

    //Получение последнего элемента
    T& back();

    //Получение первого элемента (константная версия)
    const T& front() const;

    //Получение последнего элемента (константная версия)
    const T& back() const;

    class Iterator {

        Node<T>* current;

    public:
        //Конструкторы
        Iterator(Node<T>* pos = nullptr) : current(pos) {}
        Iterator(const Iterator& other) : current(other.current) {}

        //Оператор =
        Iterator& operator=(const Iterator& other) {
            if (this != &other) { current = other.current; }
            return *this;
        }

        //Оператор *
        T& operator*() {
            if (current == nullptr) { throw std::logic_error("error"); }
            return current->val;
        }

        //Оператор ==
        bool operator==(const Iterator& other) const {
            return current == other.current;
        }

        //Оператор !=
        bool operator!=(const Iterator& other) const {
            return current != other.current;
        }

        //Оператор ++ 1
        Iterator& operator++() {
            if (current != nullptr) {
                current = current->next;
            }
            return *this;
        }

        //Оператор ++ 2 
        Iterator operator++(int) {
            Iterator temp = *this;
            ++(*this);
            return temp;
        }

        //Оператор -- 1
        Iterator& operator--() {
            if (current != nullptr) {
                current = current->prev;
            }
            return *this;
        }

        //Оператор -- 2
        Iterator operator--(int) {
            Iterator temp = *this;
            --(*this);
            return temp;
        }
    };

    //Получение итератора на начало
    Iterator begin() const { return Iterator(_head); }

    //Получение итератора на конец
    Iterator end() const { return Iterator(nullptr); }
};

//Конструктор копирования
template <class T>
List<T>::List(const List& other) : _head(nullptr), _tail(nullptr), _count(0) {
    Node<T>* current = other._head;
    while (current != nullptr) {
        push_back(current->val);
        current = current->next;
    }
}

//Деструктор
template <class T>
List<T>::~List() {
    while (_head != nullptr) {
        Node<T>* temp = _head;
        _head = _head->next;
        delete temp;
    }
}

//Оператор присваивания
template <class T>
List<T>& List<T>::operator=(const List& other) {
    if (this != &other) {
        while (_head != nullptr) {
            Node<T>* temp = _head;
            _head = _head->next;
            delete temp;
        }
        _tail = nullptr;
        _count = 0;

        Node<T>* current = other._head;
        while (current != nullptr) {
            push_back(current->val);
            current = current->next;
        }
    }
    return *this;
}

//Удаление первого элемента
template <class T>
void List<T>::pop_front() noexcept {
    if (_head == nullptr) return;

    Node<T>* temp = _head;
    _head = _head->next;

    if (_head != nullptr) {
        _head->prev = nullptr;
    }
    else {
        _tail = nullptr;
    }

    delete temp;
    _count--;
}

//Добавление элемента в начало
template <class T>
void List<T>::push_front(const T& val) noexcept {
    Node<T>* new_node = new Node<T>(val, _head, nullptr);

    if (_head != nullptr) {
        _head->prev = new_node;
    }
    else {
        _tail = new_node;
    }

    _head = new_node;
    _count++;
}

//Удаление последнего элемента
template <class T>
void List<T>::pop_back() noexcept {
    if (_tail == nullptr) return;

    Node<T>* temp = _tail;
    _tail = _tail->prev;

    if (_tail != nullptr) {
        _tail->next = nullptr;
    }
    else {
        _head = nullptr;
    }

    delete temp;
    _count--;
}

//Добавление элемента в конец
template <class T>
void List<T>::push_back(const T& val) noexcept {
    Node<T>* new_node = new Node<T>(val, nullptr, _tail);

    if (_tail == nullptr) {
        _head = _tail = new_node;
    }
    else {
        _tail->next = new_node;
        _tail = new_node;
    }
    _count++;
}

//Удаление элемента по позиции
template <class T>
void List<T>::erase(int pos) {
    if (pos < 0 || pos >= _count) return;

    if (pos == 0) {
        pop_front();
        return;
    }

    if (pos == _count - 1) {
        pop_back();
        return;
    }

    Node<T>* current = _head;
    for (int i = 0; i < pos; i++) {
        current = current->next;
    }

    current->prev->next = current->next;
    current->next->prev = current->prev;

    delete current;
    _count--;
}

//Вставка элемента по позиции
template <class T>
void List<T>::insert(int pos, const T& val) {
    if (pos < 0 || pos > _count) return;

    if (pos == 0) {
        push_front(val);
        return;
    }

    if (pos == _count) {
        push_back(val);
        return;
    }

    Node<T>* current = _head;
    for (int i = 0; i < pos; i++) {
        current = current->next;
    }

    Node<T>* new_node = new Node<T>(val, current, current->prev);
    current->prev->next = new_node;
    current->prev = new_node;
    _count++;
}

//Удаление элемента по узлу
template <class T>
void List<T>::erase(Node<T>* node) {
    if (node == nullptr || _head == nullptr) return;

    if (node == _head) {
        pop_front();
        return;
    }

    if (node == _tail) {
        pop_back();
        return;
    }

    node->prev->next = node->next;
    node->next->prev = node->prev;
    delete node;
    _count--;
}

//Вставка элемента после узла
template <class T>
void List<T>::insert(Node<T>* node, const T& val) {
    if (node == nullptr) {
        push_back(val);
        return;
    }
    if (node == _tail) {
        push_back(val);
        return;
    }
    Node<T>* new_node = new Node<T>(val, node->next, node);
    node->next->prev = new_node;
    node->next = new_node;
    _count++;
}

//Проверка на пустоту
template <class T>
bool List<T>::is_empty() {
    return _head == nullptr;
}

//Получение размера списка
template <class T>
int List<T>::size() const {
    return _count;
}

//Получение первого элемента
template <class T>
T& List<T>::front() {
    if (_head == nullptr) throw std::logic_error("List is empty");
    return _head->val;
}

//Получение последнего элемента
template <class T>
T& List<T>::back() {
    if (_tail == nullptr) throw std::logic_error("List is empty");
    return _tail->val;
}

//Получение первого элемента (константная версия)
template <class T>
const T& List<T>::front() const {
    if (_head == nullptr) throw std::logic_error("List is empty");
    return _head->val;
}

//Получение последнего элемента (константная версия)
template <class T>
const T& List<T>::back() const {
    if (_tail == nullptr) throw std::logic_error("List is empty");
    return _tail->val;
}

#define STEP_OF_CAPACITY 15

template <class T> class TVector;
template <class T> ostream& operator<<(ostream& out, const TVector<T>& dmass);

template <class T>
class TVector {

protected:
    T* _data;
    size_t _capacity;
    size_t _size;

public:
    //Итератор
    class Iterator {
        T* _ptr;
    public:
        //Конструкторы
        Iterator(T* pos = nullptr) : _ptr(pos) {}
        Iterator(const Iterator& other) : _ptr(other._ptr) {}

        //Оператор =
        Iterator& operator=(const Iterator& other) {
            if (this != &other) { _ptr = other._ptr; }
            return *this;
        }

        //Оператор *
        T& operator*() {
            if (_ptr == nullptr) throw std::logic_error("error");
            return *_ptr;
        }

        //Оператор ==
        bool operator==(const Iterator& other) const {
            return _ptr == other._ptr;
        }

        //Оператор !=
        bool operator!=(const Iterator& other) const {
            return _ptr != other._ptr;
        }

        //Оператор ++ 1
        Iterator& operator++() {
            if (_ptr != nullptr) {
                _ptr++;
            }
            return *this;
        }

        //Оператор ++ 2
        Iterator operator++(int) {
            Iterator temp = *this;
            ++(*this);
            return temp;
        }

        //Оператор -- 1
        Iterator& operator--() {
            if (_ptr != nullptr) {
                _ptr--;
            }
            return *this;
        }

        //Оператор -- 2
        Iterator operator--(int) {
            Iterator temp = *this;
            --(*this);
            return temp;
        }
    };

    //Конструктор по умолчанию
    TVector();

    //Конструктор из списка инициализации
    TVector(std::initializer_list<T> data);

    //Конструктор копирования
    TVector(const TVector& other);

    //Конструктор из массива
    TVector(const T* arr, size_t size);

    //Деструктор
    ~TVector();

    //Геттеры
    inline T& front();
    inline T& back();
    inline const T& front() const;
    inline const T& back() const;
    inline T* data() const noexcept;
    inline int size() const noexcept;
    inline int capacity() const noexcept;

    //Изменение размера вектора
    void resize(int size);

    //Перепаковка элементов после удаления
    void repacking(size_t pos);

    //Добавление элемента в начало
    void push_front(T value);

    //Добавление элемента в конец
    void push_back(T value);

    //Вставка элемента по индексу
    void insert(int pos, T value);

    //Вставка элемента по указателю
    void insert(T* pos, T value);

    //Удаление и возврат первого элемента
    T pop_front();

    //Удаление и возврат последнего элемента
    T pop_back();

    //Удаление элемента по индексу
    T erase(size_t pos);

    //Удаление элемента по указателю
    T erase(T* pos);

    //Поиск элемента в векторе
    int find(T value);

    //Очистка вектора
    void clear();

    //Проверка на пустоту
    bool isEmpty();

    //Проверка на заполненность
    bool isFull();

    //Оператор доступа по индексу
    inline T& operator[](int indx) noexcept;

    //Оператор доступа по индексу (константная версия)
    inline const T& operator[](int indx) const noexcept;

    //Получение итератора на начало
    Iterator begin() { return Iterator(_data); }

    //Получение итератора на конец
    Iterator end() { return Iterator(_data + _size); }
};

//Конструктор по умолчанию
template <typename T>
TVector<T>::TVector() : _data(nullptr), _size(0), _capacity(0) {}

//Конструктор из списка инициализации
template <typename T>
TVector<T>::TVector(std::initializer_list<T> data) {
    _size = data.size();
    _capacity = (_size + STEP_OF_CAPACITY) / STEP_OF_CAPACITY * STEP_OF_CAPACITY;
    _data = new T[_capacity];
    for (int i = 0; i < _size; i++) { _data[i] = *(data.begin() + i); }
}

//Конструктор копирования
template <class T>
TVector<T>::TVector(const TVector& other) :
    _capacity(other._capacity), _size(other._size) {
    _data = new T[_capacity];
    for (size_t i = 0; i < _size; i++) {
        _data[i] = other._data[i];
    }
}

//Конструктор из массива
template <class T>
TVector<T>::TVector(const T* arr, size_t size) :
    _capacity(size + STEP_OF_CAPACITY), _size(size) {
    _data = new T[_capacity];
    for (size_t i = 0; i < _size; i++) {
        _data[i] = arr[i];
    }
}

//Деструктор
template <typename T>
TVector<T>::~TVector() {
    if (_data != nullptr) { delete[] _data; }
}

//Получение первого элемента
template <class T>
inline T& TVector<T>::front() {
    return _data[0];
}

//Получение последнего элемента
template <class T>
inline T& TVector<T>::back() {
    return _data[_size - 1];
}

//Получение первого элемента (константная версия)
template <class T>
inline const T& TVector<T>::front() const {
    return _data[0];
}

//Получение последнего элемента (константная версия)
template <class T>
inline const T& TVector<T>::back() const {
    return _data[_size - 1];
}

//Получение указателя на данные
template <typename T>
inline T* TVector<T>::data() const noexcept { return _data; }

//Получение размера вектора
template <typename T>
inline int TVector<T>::size() const noexcept { return _size; }

//Получение емкости вектора
template <typename T>
inline int TVector<T>::capacity() const noexcept { return _capacity; }

//Изменение размера вектора
template <class T>
void TVector<T>::resize(int size) {
    if (size <= _capacity) {
        _size = size;
        return;
    }

    _capacity = size + STEP_OF_CAPACITY;
    T* newData = new T[_capacity];
    for (size_t i = 0; i < _size; i++) {
        newData[i] = _data[i];
    }
    delete[] _data;
    _data = newData;
    _size = size;
}

//Перепаковка элементов после удаления
template <class T>
void TVector<T>::repacking(size_t pos) {
    for (size_t i = pos; i < _size - 1; i++) {
        _data[i] = _data[i + 1];
    }
    _size--;
}

//Добавление элемента в начало
template <class T>
void TVector<T>::push_front(T value) {
    if (_size >= _capacity) {
        resize(_size + 1);
    }
    else {
        _size++;
    }

    for (size_t i = _size - 1; i > 0; i--) {
        _data[i] = _data[i - 1];
    }
    _data[0] = value;
}

//Добавление элемента в конец
template <typename T>
void TVector<T>::push_back(T value) {
    if (isFull()) {
        resize(_size + 1);
    }
    else {
        _size++;
    }
    _data[_size - 1] = value;
}

//Вставка элемента по индексу
template <class T>
void TVector<T>::insert(int pos, T value) {
    if (pos < 0 || pos > _size) return;

    if (pos == 0) {
        push_front(value);
        return;
    }

    if (pos == _size) {
        push_back(value);
        return;
    }

    if (_size >= _capacity) {
        resize(_size + 1);
    }
    else {
        _size++;
    }

    for (size_t i = _size - 1; i > pos; i--) {
        _data[i] = _data[i - 1];
    }
    _data[pos] = value;
}

//Вставка элемента по указателю
template <class T>
void TVector<T>::insert(T* pos, T value) {
    if (pos < _data || pos > _data + _size) return;

    size_t index = pos - _data;
    insert(index, value);
}

//Удаление и возврат первого элемента
template <class T>
T TVector<T>::pop_front() {
    if (_size == 0) return T();

    T value = _data[0];
    repacking(0);
    return value;
}

//Удаление и возврат последнего элемента
template <class T>
T TVector<T>::pop_back() {
    if (_size == 0) return T();

    T value = _data[_size - 1];
    _size--;
    return value;
}

//Удаление элемента по индексу
template <class T>
T TVector<T>::erase(size_t pos) {
    if (pos >= _size) return T();

    T value = _data[pos];
    repacking(pos);
    return value;
}

//Удаление элемента по указателю
template <class T>
T TVector<T>::erase(T* pos) {
    if (pos < _data || pos >= _data + _size) return T();

    size_t index = pos - _data;
    return erase(index);
}

//Поиск элемента в векторе
template <class T>
int TVector<T>::find(T value) {
    for (size_t i = 0; i < _size; i++) {
        if (_data[i] == value) {
            return i;
        }
    }
    return -1;
}

//Очистка вектора
template <typename T>
void TVector<T>::clear() {
    if (_data != nullptr) {
        delete[] _data;
        _data = nullptr;
        _size = 0;
        _capacity = 0;
    }
}

//Проверка на пустоту
template <class T>
bool TVector<T>::isEmpty() {
    return _size == 0;
}

//Проверка на заполненность
template <class T>
bool TVector<T>::isFull() {
    return _size == _capacity;
}

//Оператор доступа по индексу
template <class T>
inline T& TVector<T>::operator[](int indx) noexcept {
    return _data[indx];
}

//Оператор доступа по индексу (константная версия)
template <class T>
inline const T& TVector<T>::operator[](int indx) const noexcept {
    return _data[indx];
}

//Оператор вывода в поток
template <class T>
ostream& operator << <T>(ostream& out, const TVector<T>& dmass) {
    for (size_t i = 0; i < dmass.size(); i++) { out << dmass[i] << " "; }
    return out;
}