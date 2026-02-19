#include "MyRBT.h"

MyRBT::MyRBT()
{
    _root = nullptr;

    _NIL = new Node;
    _NIL->_color = _NIL->BLACK;
    _NIL->_data = nullptr;
    _NIL->_key = NULL;
    _NIL->_left = nullptr;
    _NIL->_right = nullptr;
    _NIL->_parent = nullptr;
}

MyRBT::~MyRBT()
{
    Release(_root);
    delete _NIL;
}

BOOL MyRBT::Insert(DWORD key, LPVOID data)
{
    Node* node = _root;
    Node* parent = nullptr; //새로Insert할 노드의 부모노드

    //Insert할 위치 탐색
    while (node != nullptr && node != _NIL)
    {
        //키가 중복되면 Insert불가!
        if (key == node->_key) return false;

        parent = node;
        if (key < node->_key)
            node = node->_left;
        else node = node->_right;
    }
    
    //노드 생성
    node = new Node;
    node->_key = key;
    node->_data = data;
    node->_left = _NIL;
    node->_right = _NIL;
    node->_parent = parent;
    node->_color = node->RED;

    //트리의 첫노드일경우
    if (node->_parent == nullptr || node->_parent == _NIL)
    {
        _root = node;
        node->_color = node->BLACK;
    }
    //일반적인 경우
    else
    {
        if (key < node->_parent->_key)
            node->_parent->_left = node;
        else node->_parent->_right = node;
    }


    //리밸런싱추가
    ReBalancing(node);

    return true;

}

BOOL MyRBT::Delete(DWORD key)
{
    Node* pDelete; //삭제할 노드 포인터


    Node* node = _root;

    //트리가 비어있다면 리턴
    if (node == nullptr || node == _NIL) return false;

    //지우려는 노드 찾기
    while (node != nullptr && node != _NIL)
    {
        if (key == node->_key) break;
        if (key < node->_key)
            node = node->_left;
        else node = node->_right;
    }

    //지우려는 노드가 없다면 리턴
    if (node == nullptr || node == _NIL) return false;

    //루트노드를 지우는 거라면
    Node* virtualNode = nullptr;
    if (node == _root)
    {
        virtualNode = new Node;
        virtualNode->_left = _root;
        virtualNode->_key = _root->_key + 1;

        _root->_parent = virtualNode;
    }

    //자식개수에따라 경우 나누기
    if ((node->_left == nullptr || node->_left == _NIL) && (node->_right == nullptr || node->_right == _NIL))
    //자식이 0개인경우
    {
        if (node->_key < node->_parent->_key)
            node->_parent->_left = _NIL;
        else node->_parent->_right = _NIL;
        pDelete = node;
    }
    else if ((node->_left == nullptr || node->_left == _NIL) || (node->_right == nullptr || node->_right == _NIL))
    //자식이 1개인경우
    {
        Node* childNode = node->_left;
        if (childNode == nullptr || childNode == _NIL) childNode = node->_right;

        if (node->_key < node->_parent->_key)
            node->_parent->_left = childNode;
        else node->_parent->_right = childNode;
        
        //아 이것도
        childNode->_parent = node->_parent;

        pDelete = node;
    }
    else
    //자식이 2개인경우
    {
        Node* candidate = node->_right;
        while (candidate->_left != nullptr && candidate->_left != _NIL)
            candidate = candidate->_left;


        //아 이조건도 넣어줘야하네
        if (candidate->_parent->_key < candidate->_key)
        {
            candidate->_parent->_right = candidate->_right;
        }
        else
        {
            candidate->_parent->_left = candidate->_right;
        }

        //아미친 이것도 넣어줘야하네
        if(candidate->_right != nullptr && candidate->_right != _NIL)
        candidate->_right->_parent = candidate->_parent;

        node->_key = candidate->_key;
        node->_data = candidate->_data;

        pDelete = candidate;
    }
    //가상노드 해제
    if (virtualNode != nullptr)
    {
        _root = virtualNode->_left;
        delete virtualNode;
    }

    //루트노드가 NIL됐다면 루트노드를 삭제한것이므로 리밸런싱안함
    if (_root == _NIL)
    {
        delete pDelete;
        return true;
    }


    //레드노드 삭제라면 리밸런싱안함
    if (pDelete->_color == pDelete->RED)
    {
        delete pDelete;
        return true;
    }

    

    
    //블랙노드삭제라면

    //지울노드의 자식노드기준으로 리밸런싱해야하므로 자식노드 찾기.
    Node* b = pDelete->_left;
    if (b == nullptr || b == _NIL)
        b = pDelete->_right;

    //양쪽자식노드가 NIL이라면 NIL의 부모를 지울노드의 부모로 이어주기. (내가 NIL일때 이어주는 코드를 안써서 여기서 써야겠음)
    if (b == _NIL) _NIL->_parent = pDelete->_parent;

    //삭제하고
    delete pDelete;

    //리밸런싱
    ReBalancingDelete(b);

    return true;
}

BOOL MyRBT::Search(DWORD key,LPVOID* data)
{
    Node* node = _root;
    while (node != nullptr && node != _NIL)
    {
        if (key == node->_key)
        {
            *data = node->_data;
            return true;
        }

        if (key < node->_key)
            node = node->_left;
        else node = node->_right;
    }
    return false;
}

void MyRBT::Release(Node* root)
{
    if (root == nullptr || root == _NIL) return;

    Release(root->_left);
    Release(root->_right);
    if (root->_parent == nullptr) _root = nullptr;
    delete root;
}

BOOL MyRBT::ReBalancing(Node* base)
{
    while (1)
    {
        //루트노드까지 올라왔다면 루트 블랙으로 다시 바꿔주면 리밸런싱 끝.
        if (base == _root)
        {
            base->_color = base->BLACK;
            return FALSE;
        }

        //부모가 블랙이라면 리밸런싱 할필요없고요.
        if (base->_parent->_color == base->BLACK) return FALSE;


        //리밸런싱 필요한 상황


        //부모 정하기
        Node* parent = base->_parent;

        //할배 정하기
        Node* grandP = parent->_parent;

        //삼촌 정하기
        Node* uncle;
        if (grandP->_left == parent) uncle = grandP->_right;
        else uncle = grandP->_left;

        //1. 삼촌색확인

        //1-1)삼촌이 레드라면
        // 색조정하고 할배기준 다시 리밸런싱
        if (uncle->_color == uncle->RED)
        {
            uncle->_color = uncle->BLACK;
            parent->_color = parent->BLACK;
            grandP->_color = grandP->RED;
            base = grandP;
            continue;
        }

        //1-2)삼촌이 블랙이라면

        //2.부모가 할배의 왼쪽자식인지 오른쪽자식인지 상황을 구분해야한다.
        // 그저 반대의 상황이라서 코드가 더러워짐..
        
        //2-1)부모가 할배의 왼쪽자식일 때
        if (parent == grandP->_left)
        {

            //3. 내(Base)가 부모의 왼쪽자식인지 오른쪽자식인지 구분해야한다.
            // 오른쪽 자식이면 부분회전해준다음, 왼쪽자식인경우로 생각할 거임.
            
            //3-1) 내가 부모의 오른쪽자식일 때 조정해주기
            if (base == parent->_right)
            {
                //1. 할배와 나 연결
                grandP->_left = base;
                base->_parent = grandP;

                //2. 부모의 오른쪽 자식 위치에 나의 왼쪽자식 넣어주기
                parent->_right = base->_left;
                base->_left->_parent = parent;
                
                //3. 나의 왼쪽자식위치에 부모넣어주기
                base->_left = parent;
                parent->_parent = base;

                //4. 3-2를 진행하기위해 부모와 자식 변경
                Node* temp = base;
                base = parent;
                parent = temp;
            }
            
            //3-2) 내가 부모의 왼쪽자식인 경우
            // 우회전하여 할배를 부모 오른쪽자식으로 변경할것임.(아래는 그 과정)
                       
            //1. 부모와 '할배의부모'를 연결
            //근데 할배가 루트노드라면 할배의부모는 없다.
            if (grandP == _root)
            {
                _root = parent;
                parent->_parent = nullptr;
            }
            //할배가 루트노드가 아니라면
            else
            {
                Node* grandP_parent = grandP->_parent;
                if (grandP_parent->_left == grandP)
                {
                    grandP_parent->_left = parent;
                    parent->_parent = grandP_parent;
                }
                else
                {
                    grandP_parent->_right = parent;
                    parent->_parent = grandP_parent;
                }
            }

            //2. 할배의 왼쪽자식 위치에 부모의 오른쪽자식 넣어주기
            grandP->_left = parent->_right;
            parent->_right->_parent = grandP;

            //3. 부모의 오른쪽자식위치에 할배 넣어주기
            parent->_right = grandP;
            grandP->_parent = parent;

            //4. 부모를 검정, 할배를 빨강으로 변경
            parent->_color = parent->BLACK;
            grandP->_color = grandP->RED;
        }

        //2-2)부모가 할배의 오른쪽자식일 때
        else
        {
            //3. 내(Base)가 부모의 왼쪽자식인지 오른쪽자식인지 구분해야한다.
           // 여기서는 왼쪽자식이면 부분회전해준다음, 오른쪽자식인경우로 생각할 거임.

           //3-1) 내가 부모의 왼쪽자식일 때 조정해주기
            if (base == parent->_left)
            {
                //1. 할배와 나 연결
                grandP->_right = base;
                base->_parent = grandP;

                //2. 부모의 왼쪽 자식 위치에 나의 오른쪽자식 넣어주기
                parent->_left = base->_right;
                base->_right->_parent = parent;

                //3. 나의 오른쪽자식위치에 부모넣어주기
                base->_right = parent;
                parent->_parent = base;

                //4. 3-2를 진행하기위해 부모와 자식 변경
                Node* temp = base;
                base = parent;
                parent = temp;
            }

            //3-2) 내가 부모의 오른쪽자식인 경우
            // 좌회전하여 할배를 부모 왼쪽자식으로 변경할것임.(아래는 그 과정)

            //1. 부모와 '할배의부모'를 연결
            //근데 할배가 루트노드라면 할배의부모는 없다.
            if (grandP == _root)
            {
                _root = parent;
                parent->_parent = nullptr;
            }
            //할배가 루트노드가 아니라면
            else
            {
                Node* grandP_parent = grandP->_parent;
                if (grandP_parent->_left == grandP)
                {
                    grandP_parent->_left = parent;
                    parent->_parent = grandP_parent;
                }
                else
                {
                    grandP_parent->_right = parent;
                    parent->_parent = grandP_parent;
                }
            }

            //2. 할배의 오른쪽자식 위치에 부모의 왼쪽자식 넣어주기
            grandP->_right = parent->_left;
            parent->_left->_parent = grandP;

            //3. 부모의 왼쪽쪽자식위치에 할배 넣어주기
            parent->_left = grandP;
            grandP->_parent = parent;

            //4. 부모를 검정, 할배를 빨강으로 변경
            parent->_color = parent->BLACK;
            grandP->_color = grandP->RED;
        }
        
        break;
    }

    return TRUE;
}

BOOL MyRBT::ReBalancingDelete(Node* base)
{
    //이 함수 실행했다는 것 자체가 Delete에서 검정노드를 삭제하였음.
    // 그래서 base기준 검정노드가 1개 부족한 상황임.

    while (1)
    {
        
        //기준노드가 빨간색이라면 검정색으로 바꿔주기만하면 리밸런싱 끝!
        if (base->_color == base->RED)
        {
            base->_color = base->BLACK;
            return TRUE;
        }

        // 여기서부터는 base는 무조건 검정 (회전시켜서 부모를 검정으로 고정박아버리고, sibling이 부모의 색을 가지게 하는 식으로 해결해야함)
        
        //부모 구하기
        //부모가 없다는 것은 1.Delete에서 루트노드를 지웠다 or 2.반복문돌다가 기준노드가 루트노드가 된 것이므로 리밸런싱 할필요가 없음.
        Node* parent = base->_parent;
        if (parent == nullptr) return FALSE;

        //형제 구하기
        Node* sibling = parent->_left;

        //기준노드가 부모의 왼쪽자식인 상황
        if (sibling == base)
        {
            sibling = parent->_right;

            // Sibling의 색이 빨간색이라면
            // 위에서 말한 회전방식으로는 , 반대편으로 넘어가는 Sibling의 자식이 절대 기존의 블랙개수를 가질 수 없음.
            // 그래서 회전은 시키되, sibling과 parent의 색을 바꾼후 다시 base를 기준으로 리밸런싱한다.
            // 그렇게하면 다시 리밸런싱할 때 base,parent,sibling 모두 검정이 됨.
            if (sibling->_color == sibling->RED)
            {
                //1.sibling과 grandP연결하기
                if (parent == _root)
                {
                    _root = sibling;
                    sibling->_parent = nullptr;
                }
                else
                {
                    Node* grandP = parent->_parent;
                    sibling->_parent = grandP;
                    if (grandP->_left == parent)
                        grandP->_left = sibling;
                    else grandP->_right = sibling;
                }
                //2. sibling의 왼쪽자식을  parent의 오른쪽자식위치에 넣어주기
                parent->_right = sibling->_left;
                sibling->_left->_parent = parent;

                //3. sibling과 parent 연결하기
                sibling->_left = parent;
                parent->_parent = sibling;

                //4. sibling과 parent 색 변경
                sibling->_color = sibling->BLACK;
                parent->_color = parent->RED;

                //5. base기준으로 다시 리밸런싱하기!
                continue;
            }

            //여기까지왔으면 Base도 검정, Sibling도 검정임
            

            //Sibling의 자식중에 회전시켰을 때 위치가 바뀌지 않는 자식의 색이 검정이라면... 또 상황이 나뉜다 
            // 1. 그놈의 형제가 빨강이다? 부분회전시켜서 그놈의 색을 빨강으로 만들어주고, 빨강인 상황을 실행하면됨.
            // 2. 그놈의 형제도 검정이다? sibling을 빨강으로 바꾸고 parent기준으로 검정이 -1되므로 parent를 기준으로잡고 리밸런싱 다시 들어가면됨
            if (sibling->_right->_color == sibling->BLACK)
            {
                //sibling의 자식이 둘다 검정 검정이다.
                if (sibling->_left->_color == sibling->BLACK)
                {
                    sibling->_color = sibling->RED;
                    base = parent;
                    continue;
                }

                //회전시켰을 때 위치바뀌는애의 색이 빨강이다
                else
                {
                    Node* sibling_left = sibling->_left;

                    //1.parent와 Sibling의 왼쪽자식 연결
                    parent->_right = sibling_left;
                    sibling_left->_parent = parent;

                    //2.Sibling과 Sibling왼쪽자식의 오른쪽자식 연결
                    sibling->_left = sibling_left->_right;
                    sibling_left->_right->_parent = sibling;

                    //3.Sibling왼쪽자식과 Sibling 연결
                    sibling_left->_right = sibling;
                    sibling->_parent = sibling_left;

                    //4.색바꾸기
                    sibling_left->_color = sibling_left->BLACK;
                    sibling->_color = sibling->RED;

                    //5. Sibling바꿔주고 밑으로 내려가기
                    sibling = sibling_left;
                }
            }
            
            //Sibling의 자식중에 회전시켰을 때 위치가 바뀌지 않는 자식의 색이 빨강이라면, 회전시키고 그 색을 검정으로 바꾸면 리밸런싱 끝.
            
            // 코드 깔끔하게 짜기 귀찮으므로 위에 회전코드 복붙하기...
            
            //1.sibling과 grandP연결하기
            if (parent == _root)
            {
                _root = sibling;
                sibling->_parent = nullptr;
            }
            else
            {
                Node* grandP = parent->_parent;
                sibling->_parent = grandP;
                if (grandP->_left == parent)
                    grandP->_left = sibling;
                else grandP->_right = sibling;
            }
            //2. sibling의 왼쪽자식을  parent의 오른쪽자식위치에 넣어주기
            parent->_right = sibling->_left;
            sibling->_left->_parent = parent;

            //3. sibling과 parent 연결하기
            sibling->_left = parent;
            parent->_parent = sibling;

            //여기부터다르네(근데 애초에 이렇게짰으면 여기도 똑같을듯)
            //4. sibling과 parent 색 변경
            sibling->_color = parent->_color;
            parent->_color = parent->BLACK;

            //5. 이제 여기서 레드였던애를 검정으로 바꿔주면 리밸런싱끝!!!!!!!!!!!!!!!!!
            sibling->_right->_color = sibling->BLACK;
            return TRUE;
        }




        //기준노드가 부모의 오른쪽자식인 상황
        else
        {


            // Sibling의 색이 빨간색이라면
            // 위에서 말한 회전방식으로는 , 반대편으로 넘어가는 Sibling의 자식이 절대 기존의 블랙개수를 가질 수 없음.
            // 그래서 회전은 시키되, sibling과 parent의 색을 바꾼후 다시 base를 기준으로 리밸런싱한다.
            // 그렇게하면 다시 리밸런싱할 때 base,parent,sibling 모두 검정이 됨.
            if (sibling->_color == sibling->RED)
            {
                //1.sibling과 grandP연결하기
                if (parent == _root)
                {
                    _root = sibling;
                    sibling->_parent = nullptr;
                }
                else
                {
                    Node* grandP = parent->_parent;
                    sibling->_parent = grandP;
                    if (grandP->_left == parent)
                        grandP->_left = sibling;
                    else grandP->_right = sibling;
                }
                //2. sibling의 오른쪽자식을  parent의 왼쪽자식위치에 넣어주기
                parent->_left = sibling->_right;
                sibling->_right->_parent = parent;

                //3. sibling과 parent 연결하기
                sibling->_right = parent;
                parent->_parent = sibling;

                //4. sibling과 parent 색 변경
                sibling->_color = sibling->BLACK;
                parent->_color = parent->RED;

                //5. base기준으로 다시 리밸런싱하기!
                continue;
            }

            //여기까지왔으면 Base도 검정, Sibling도 검정임


            //Sibling의 자식중에 회전시켰을 때 위치가 바뀌지 않는 자식의 색이 검정이라면... 또 상황이 나뉜다 
            // 1. 그놈의 형제가 빨강이다? 부분회전시켜서 그놈의 색을 빨강으로 만들어주고, 빨강인 상황을 실행하면됨.
            // 2. 그놈의 형제도 검정이다? sibling을 빨강으로 바꾸고 parent기준으로 검정이 -1되므로 parent를 기준으로잡고 리밸런싱 다시 들어가면됨
            if (sibling->_left->_color == sibling->BLACK)
            {
                //sibling의 자식이 둘다 검정 검정이다.
                if (sibling->_right->_color == sibling->BLACK)
                {
                    sibling->_color = sibling->RED;
                    base = parent;
                    continue;
                }

                //회전시켰을 때 위치바뀌는애의 색이 빨강이다
                else
                {
                    Node* sibling_right = sibling->_right;

                    //1.parent와 Sibling의 왼쪽자식 연결
                    parent->_left = sibling_right;
                    sibling_right->_parent = parent;

                    //2.Sibling과 Sibling오른쪽자식의 왼쪽자식 연결
                    sibling->_right = sibling_right->_left;
                    sibling_right->_left->_parent = sibling;

                    //3.Sibling오른쪽자식과 Sibling 연결
                    sibling_right->_left = sibling;
                    sibling->_parent = sibling_right;

                    //4.색바꾸기
                    sibling_right->_color = sibling_right->BLACK;
                    sibling->_color = sibling->RED;

                    //5. Sibling바꿔주고 밑으로 내려가기
                    sibling = sibling_right;
                }
            }

            //Sibling의 자식중에 회전시켰을 때 위치가 바뀌지 않는 자식의 색이 빨강이라면, 회전시키고 그 색을 검정으로 바꾸면 리밸런싱 끝.

            // 코드 깔끔하게 짜기 귀찮으므로 위에 회전코드 복붙하기...

            //1.sibling과 grandP연결하기
            if (parent == _root)
            {
                _root = sibling;
                sibling->_parent = nullptr;
            }
            else
            {
                Node* grandP = parent->_parent;
                sibling->_parent = grandP;
                if (grandP->_left == parent)
                    grandP->_left = sibling;
                else grandP->_right = sibling;
            }
            //2. sibling의 오른쪽자식을  parent의 왼쪽자식위치에 넣어주기
            parent->_left = sibling->_right;
            sibling->_right->_parent = parent;

            //3. sibling과 parent 연결하기
            sibling->_right = parent;
            parent->_parent = sibling;

            //여기부터다르네(근데 애초에 이렇게짰으면 여기도 똑같을듯)
            //4. sibling과 parent 색 변경
            sibling->_color = parent->_color;
            parent->_color = parent->BLACK;

            //5. 이제 여기서 레드였던애를 검정으로 바꿔주면 리밸런싱끝!!!!!!!!!!!!!!!!!
            sibling->_left->_color = sibling->BLACK;
            return TRUE;
        }

    }
}

long MyRBT::GetHeight(Node* root)
{
    if (root == nullptr || root == _NIL) return -1;
    long leftHeight = GetHeight(root->_left);
    long rightHeight = GetHeight(root->_right);

    return (leftHeight > rightHeight) ? leftHeight+1 : rightHeight+1;

}




