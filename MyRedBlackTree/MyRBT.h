#pragma once
#include <wtypes.h>

typedef struct Node
{
	enum MyColor
	{
		BLACK = 0,
		RED = 1
	};
	
	MyColor _color; // 컬러
	DWORD _key;     // key값 (중복안됨)
	LPVOID _data;   // 안쓸건데 그냥 뭔가 있어보이려고 넣었음
	Node* _parent; //부모노드
	Node* _left;   //왼쪽자식노드
	Node* _right;  //오른쪽자식노드
}Node;

class MyRBT
{
public:
	MyRBT();
	~MyRBT();
	BOOL Insert(DWORD key, LPVOID data = nullptr);
	BOOL Delete(DWORD key);
	BOOL Search(DWORD key,LPVOID *pData);
	void Release(Node* root); //모든 노드 해제
	
	BOOL ReBalancing(Node* base);
	BOOL ReBalancingDelete(Node* base);


	//트리의 높이얻기 (필요없네)
	long GetHeight(Node* root);

	Node* _root; //루트노드
	Node* _NIL;  //NIL 노드
};