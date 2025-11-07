#include <iostream>
using namespace std;

template <class T>
struct Element
{
	// Данные
	T data;
	// Адрес следующего элемента списка
	Element<T>* Next;
};

// Односвязный список
template <class T>
class List
{
	// Адрес головного элемента списка
	Element<T>* Head;
	// Адрес головного элемента списка
	Element<T>* Tail;
	// Количество элементов списка
	int Count;

public:
	// Конструктор
	List();
	// Деструктор
	~List();

	// Добавление элемента в список
	// (Новый элемент становится последним)
	void Add(T key);

	// Удаление элемента списка
	// (Удаляется головной элемент)
	void Del();
	// Удаление всего списка
	void DelAll();

	// Распечатка содержимого списка
	// (Распечатка начинается с головного элемента)
	void Print();

	// Получение количества элементов, находящихся в списке
	int GetCount();

	//вставка элемента в заданную позицию,
	void AddToPosition(T data, int i);

	//удаление элемента по заданной позиции,
	void DelFromPosition(int i);

	//поиск заданного элемента
	T Search(T data);
};

template <class T>
List<T>::List()
{
	// Изначально список пуст
	Head = Tail = NULL;
	Count = 0;
}

template <class T>
List<T>::~List()
{
	// Вызов функции удаления
	DelAll();
}

template<class T>
int List<T>::GetCount()
{
	// Возвращаем количество элементов
	return Count;
}

template<class T>
void List<T>::AddToPosition(T data, int i)
{
	Element<T>* add = new Element<T>;
	Element<T>* n = NULL;
	add->data = data;
	add->Next = NULL;
	Element<T>* temp = Head;

	for (int j = 0; j < i-1; j++)
	{
		temp = temp->Next;
	}
	n = temp->Next;
	temp->Next = add;
	add->Next = n;
}

template<class T>
void List<T>::DelFromPosition(int i)
{
	Element<T>* temp = Head;
	

	for (int j = 0; j < i-1; j++)
	{
		temp = temp->Next;
	}
	Element<T>* n = temp;
	temp = temp->Next;
	n->Next = temp->Next;
	delete temp;
}

template<class T>
T List<T>::Search(T key)
{
	Element* temp = Head;
	
	while (temp != 0)
	{
		if (temp->data == key)
		{
			return temp;
		}
		temp = temp->Next;
	}
}

template<class T>
void List<T>::Add(T data)
{
	// создание нового элемента
	Element<T>* temp = new Element<T>;

	// заполнение данными
	temp->data = data;
	// следующий элемент отсутствует
	temp->Next = NULL;
	// новый элемент становится последним элементом списка
	// если он не первый добавленный
	if (Head != NULL) {
		Tail->Next = temp;
		Tail = temp;
	}
	// новый элемент становится единственным
	// если он первый добавленный
	else {
		Head = Tail = temp;
	}
}

template<class T>
void List<T>::Del()
{
	// запоминаем адрес головного элемента
	Element<T>* temp = Head;
	// перебрасываем голову на следующий элемент
	Head = Head->Next;
	// удаляем бывший головной элемент
	delete temp;
}

template<class T>
void List<T>::DelAll()
{
	// Пока еще есть элементы
	while (Head != 0)
		// Удаляем элементы по одному
		Del();
}

template<class T>
void List<T>::Print()
{
	// запоминаем адрес головного элемента
	Element<T>* temp = Head;
	// Пока еще есть элементы
	while (temp != 0)
	{
		// Выводим данные
		cout << temp->data << " ";
		// Переходим на следующий элемент
		temp = temp->Next;
	}
	cout << "\n\n";
}

// Тестовый пример
void main()
{
	// Создаем объект класса List
	List<char> lst;

	// Тестовая строка
	char s[] = "Hello, World !!!\n";
	// Выводим строку
	cout << s << "\n\n";
	// Определяем длину строки
	int len = strlen(s);
	// Загоняем строку в список
	for (int i = 0; i < len; i++)
		lst.Add(s[i]);
	// Распечатываем содержимое списка
	lst.Print();
	// Удаляем три элемента списка
	lst.Del();
	lst.Del();
	lst.Del();
	//Распечатываем содержимое списка
	lst.Print();
	lst.AddToPosition('a', 3);
	lst.Print();
	lst.DelFromPosition(3);
	lst.Print();
}

