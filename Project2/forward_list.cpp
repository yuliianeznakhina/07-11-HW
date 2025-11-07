#include <iostream>
using namespace std;

template <class T>
struct Element
{
	// Äàííûå
	T data;
	// Àäðåñ ñëåäóþùåãî ýëåìåíòà ñïèñêà
	Element<T>* Next;
};

// Îäíîñâÿçíûé ñïèñîê
template <class T>
class List
{
	// Àäðåñ ãîëîâíîãî ýëåìåíòà ñïèñêà
	Element<T>* Head;
	// Àäðåñ ãîëîâíîãî ýëåìåíòà ñïèñêà
	Element<T>* Tail;
	// Êîëè÷åñòâî ýëåìåíòîâ ñïèñêà
	int Count;

public:
	// Êîíñòðóêòîð
	List();
	// Äåñòðóêòîð
	~List();

	// Äîáàâëåíèå ýëåìåíòà â ñïèñîê
	// (Íîâûé ýëåìåíò ñòàíîâèòñÿ ïîñëåäíèì)
	void Add(T key);

	// Óäàëåíèå ýëåìåíòà ñïèñêà
	// (Óäàëÿåòñÿ ãîëîâíîé ýëåìåíò)
	void Del();
	// Óäàëåíèå âñåãî ñïèñêà
	void DelAll();

	// Ðàñïå÷àòêà ñîäåðæèìîãî ñïèñêà
	// (Ðàñïå÷àòêà íà÷èíàåòñÿ ñ ãîëîâíîãî ýëåìåíòà)
	void Print();

	// Ïîëó÷åíèå êîëè÷åñòâà ýëåìåíòîâ, íàõîäÿùèõñÿ â ñïèñêå
	int GetCount();

	//âñòàâêà ýëåìåíòà â çàäàííóþ ïîçèöèþ,
	void AddToPosition(T data, int i);

	//óäàëåíèå ýëåìåíòà ïî çàäàííîé ïîçèöèè,
	void DelFromPosition(int i);

	//ïîèñê çàäàííîãî ýëåìåíòà
	T Search(T data);
};

template <class T>
List<T>::List()
{
	// Èçíà÷àëüíî ñïèñîê ïóñò
	Head = Tail = NULL;
	Count = 0;
}

template <class T>
List<T>::~List()
{
	// Âûçîâ ôóíêöèè óäàëåíèÿ
	DelAll();
}

template<class T>
int List<T>::GetCount()
{
	// Âîçâðàùàåì êîëè÷åñòâî ýëåìåíòîâ
	return Count;
}

//------------- 2 --------------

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
	return NULL;
}

//------------- 2 --------------

template<class T>
void List<T>::Add(T data)
{
	// ñîçäàíèå íîâîãî ýëåìåíòà
	Element<T>* temp = new Element<T>;

	// çàïîëíåíèå äàííûìè
	temp->data = data;
	// ñëåäóþùèé ýëåìåíò îòñóòñòâóåò
	temp->Next = NULL;
	// íîâûé ýëåìåíò ñòàíîâèòñÿ ïîñëåäíèì ýëåìåíòîì ñïèñêà
	// åñëè îí íå ïåðâûé äîáàâëåííûé
	if (Head != NULL) {
		Tail->Next = temp;
		Tail = temp;
	}
	// íîâûé ýëåìåíò ñòàíîâèòñÿ åäèíñòâåííûì
	// åñëè îí ïåðâûé äîáàâëåííûé
	else {
		Head = Tail = temp;
	}
}

template<class T>
void List<T>::Del()
{
	// çàïîìèíàåì àäðåñ ãîëîâíîãî ýëåìåíòà
	Element<T>* temp = Head;
	// ïåðåáðàñûâàåì ãîëîâó íà ñëåäóþùèé ýëåìåíò
	Head = Head->Next;
	// óäàëÿåì áûâøèé ãîëîâíîé ýëåìåíò
	delete temp;
}

template<class T>
void List<T>::DelAll()
{
	// Ïîêà åùå åñòü ýëåìåíòû
	while (Head != 0)
		// Óäàëÿåì ýëåìåíòû ïî îäíîìó
		Del();
}

template<class T>
void List<T>::Print()
{
	// çàïîìèíàåì àäðåñ ãîëîâíîãî ýëåìåíòà
	Element<T>* temp = Head;
	// Ïîêà åùå åñòü ýëåìåíòû
	while (temp != 0)
	{
		// Âûâîäèì äàííûå
		cout << temp->data << " ";
		// Ïåðåõîäèì íà ñëåäóþùèé ýëåìåíò
		temp = temp->Next;
	}
	cout << "\n\n";
}

// Òåñòîâûé ïðèìåð
void main()
{
	// Ñîçäàåì îáúåêò êëàññà List
	List<char> lst;

	// Òåñòîâàÿ ñòðîêà
	char s[] = "Hello, World !!!\n";
	// Âûâîäèì ñòðîêó
	cout << s << "\n\n";
	// Îïðåäåëÿåì äëèíó ñòðîêè
	int len = strlen(s);
	// Çàãîíÿåì ñòðîêó â ñïèñîê
	for (int i = 0; i < len; i++)
		lst.Add(s[i]);
	// Ðàñïå÷àòûâàåì ñîäåðæèìîå ñïèñêà
	lst.Print();
	// Óäàëÿåì òðè ýëåìåíòà ñïèñêà
	lst.Del();
	lst.Del();
	lst.Del();
	//Ðàñïå÷àòûâàåì ñîäåðæèìîå ñïèñêà
	lst.Print();
	lst.AddToPosition('a', 3);
	lst.Print();
	lst.DelFromPosition(3);
	lst.Print();
}

