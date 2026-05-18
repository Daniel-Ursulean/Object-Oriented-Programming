#pragma once


template <typename K, typename V>
struct pair {
	K key;
	V value;
};

template <typename K, typename V>
struct entry {
	K key;
	V value;
	int index;
};

template<typename K, typename V>
class MapIterator {
public:
	pair<K,V>* p;
	int index;
	MapIterator& operator++() { index++; p++; return *this; }
	bool operator !=(MapIterator it2) { return p != it2.p; }
	entry<K, V>& operator *() { 
		entry<K, V> e;
		e.index = index;
		e.key = p->key;
		e.value = p->value;
		return e; 
	}
};

template <typename K, typename V>
class Map {
public:
	int n = 0;
	pair<K, V> m[100];

	MapIterator<K, V> begin();
	MapIterator<K, V> end();
	V& operator [](K key);
	void Set(K key, V value);
	bool Get(const K& key, V& value);
	int Count();
	void Clear();
	bool Delete(const K& key);
	bool Includes(const Map<K, V>& map);
};

template<typename K, typename V>
MapIterator<K,V> Map<K, V>::begin()
{
	MapIterator<K, V> tmp;
	tmp.p = &m[0];         
	tmp.index = 0;
	return tmp;
}

template<typename K, typename V>
MapIterator<K, V> Map<K, V>::end()
{
	MapIterator<K, V> tmp;
	tmp.p = &m[n];          
	tmp.index = 0;
	return tmp;
}

template<typename K, typename V>
V& Map<K, V>::operator[](K key)
{
	int i = 0;
	for (int i = 0; i < n; i++) {
		if (m[i].key == key) {
			return m[i].value;
		}
	}
	m[n++].key = key;
	return this->m[n-1].value;
}

template<typename K, typename V>
void Map<K, V>::Set(K key, V value)
{
	for (int i = 0; i < n; i++) {
		if (m[i].key == key) {
			m[i].value=value;
			return;
		}
	}
	m[n++].key = key;
	return this->m[n - 1].value;
}

template<typename K, typename V>
bool Map<K, V>::Get(const K& key, V& value)
{
	for (int i = 0; i < n; i++) {
		if (m[i].key == key) {
			value = m[i].value;
			return true;
		}
	}
	return false;
}

template<typename K, typename V>
int Map<K, V>::Count()
{
	return n;
}

template<typename K, typename V>
void Map<K, V>::Clear()
{
	n = 0;
	return;
}

template<typename K, typename V>
bool Map<K, V>::Delete(const K& key)
{
	bool l = 0;
	for (int i = 0; i < n; i++) {
		if (m[i].key == key)
			l = 1, n--;
		if (l)
			m[i] = m[i + 1];
	}
	if (l)
		return true;
	return false;
}

template<typename K, typename V>
bool Map<K, V>::Includes(const Map<K, V>& map)
{

	for (int i = 0; i < map.n; i++) 
	{
		bool l = false;

		for (int j = 0; j < n; j++) 
		{
			if (m[j].key == map.m[i].key) {
				l = true;
				break;
			}
		}
		if (!l) return false;

	}
}

