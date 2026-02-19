// MyRedBlackTree.cpp : 애플리케이션에 대한 진입점을 정의합니다.
//

#include "framework.h"
#include "MyRedBlackTree.h"
#include "MyRBT.h"
#include <ctime>

#define MAX_LOADSTRING 100

// 전역 변수:
#define GRID_WIDTH 100 //그리드 몇개?
#define GRID_HEIGHT 20 //그리드 몇개?
int gridSize = 32; //그리드 사이즈
HBRUSH hTileBrush; //브러쉬 핸들
HPEN hGridPen;     //펜 핸들
//더블버퍼링용
HBITMAP hMemDCBitMap;
HBITMAP hMemDCBitMapOld;
HDC hMemDC;
RECT memDCRect;



MyRBT bst;             //이진탐색트리

HINSTANCE hInst;                                // 현재 인스턴스입니다.
WCHAR szTitle[MAX_LOADSTRING];                  // 제목 표시줄 텍스트입니다.
WCHAR szWindowClass[MAX_LOADSTRING];            // 기본 창 클래스 이름입니다.

// 이 코드 모듈에 포함된 함수의 선언을 전달합니다:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);
//그리드 그리는함수
void RenderGrid(HDC hdc);
void PrintMyTree(HDC hdc, MyRBT* bst);
//PrintMyTree에서 호출하는 함수
void PrintNode(HDC hdc, Node* node, DWORD& x, DWORD& y, DWORD* cx = nullptr, DWORD* cy = nullptr);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR    lpCmdLine,
    _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // TODO: 여기에 코드를 입력합니다.

    // 전역 문자열을 초기화합니다.
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_MYREDBLACKTREE, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    // 애플리케이션 초기화를 수행합니다:
    if (!InitInstance(hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_MYREDBLACKTREE));

    MSG msg;

    // 기본 메시지 루프입니다:
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int)msg.wParam;
}



//
//  함수: MyRegisterClass()
//
//  용도: 창 클래스를 등록합니다.
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = hInstance;
    wcex.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_MYREDBLACKTREE));
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_MYREDBLACKTREE);
    wcex.lpszClassName = szWindowClass;
    wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

//
//   함수: InitInstance(HINSTANCE, int)
//
//   용도: 인스턴스 핸들을 저장하고 주 창을 만듭니다.
//
//   주석:
//
//        이 함수를 통해 인스턴스 핸들을 전역 변수에 저장하고
//        주 프로그램 창을 만든 다음 표시합니다.
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
    hInst = hInstance; // 인스턴스 핸들을 전역 변수에 저장합니다.

    HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, hInstance, nullptr);

    if (!hWnd)
    {
        return FALSE;
    }




    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    return TRUE;
}

//
//  함수: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  용도: 주 창의 메시지를 처리합니다.
//
//  WM_COMMAND  - 애플리케이션 메뉴를 처리합니다.
//  WM_PAINT    - 주 창을 그립니다.
//  WM_DESTROY  - 종료 메시지를 게시하고 반환합니다.
//
//
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
    {
        srand((unsigned)time(NULL));
        hGridPen = CreatePen(PS_SOLID, 1, RGB(200, 200, 200));
        hTileBrush = CreateSolidBrush(RGB(100, 100, 100));


        HDC hdc = GetDC(hWnd); //기존DC얻고
        GetClientRect(hWnd, &memDCRect); //기존클라(비트맵) 크기 받아와서
        hMemDCBitMap = CreateCompatibleBitmap(hdc, memDCRect.right, memDCRect.bottom); //기존 속성과, 크기 넣어서 비트맵생성
        hMemDC = CreateCompatibleDC(hdc); //새로운 dc도 생성
        ReleaseDC(hWnd, hdc); //핸들얻은거 반환해주고
        hMemDCBitMapOld = (HBITMAP)SelectObject(hMemDC, hMemDCBitMap); //새로만든dc와 새로만든 비트맵 연결








        break;
    }
    case WM_COMMAND:
    {
        int wmId = LOWORD(wParam);
        // 메뉴 선택을 구문 분석합니다:
        switch (wmId)
        {
        case IDM_ABOUT:
            DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
            break;
        case IDM_EXIT:
            DestroyWindow(hWnd);
            break;
        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
    }
    break;
    case WM_KEYUP:
    {
        switch (wParam)
        {
            //1번키
        case 0x31:
            bst.Insert(rand() % 1000);
            break;

            //2번키
        case 0x32:
        {
            bst.Insert(20355449);


            break;
        }
        case 0x33:
            bst.Insert(126254070);

            break;
        case 0x34:
            bst.Insert(91461961);

            break;
        case 0x35:
            bst.Insert(132490616);

            break;
        case 0x36:
            bst.Insert(53108147);

            break;
        case 0x37:
            bst.Delete(105850096);
            bst.Delete(123808060);
            break;
        case 0x38:
            bst.Delete(10112886);
            break;
        case 0x39:
            bst.Delete(82070700);
            break;
        case 0x30:
            bst.Delete(126557140);
            bst.Delete(93856620);
            break;
        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
        InvalidateRect(hWnd, NULL, false);
        break;
    }
    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        // TODO: 여기에 hdc를 사용하는 그리기 코드를 추가합니다...

        PatBlt(hMemDC, 0, 0, memDCRect.right, memDCRect.bottom, WHITENESS); //dc흰색으로 밀고




        RenderGrid(hMemDC); //그리드그리고

        PrintMyTree(hMemDC, &bst); //트리 그리기



        BitBlt(hdc, 0, 0, memDCRect.right, memDCRect.bottom, hMemDC, 0, 0, SRCCOPY);//memDC windowsDC로 출력
        EndPaint(hWnd, &ps);
    }
    break;
    case WM_DESTROY:
        //더블버퍼링용 리소스 해제
        SelectObject(hMemDC, hMemDCBitMapOld);
        DeleteObject(hMemDCBitMap);
        DeleteObject(hMemDC);
        PostQuitMessage(0);
        break;
    case WM_SIZE:
    {
        SelectObject(hMemDC, hMemDCBitMapOld);
        DeleteObject(hMemDCBitMap);
        DeleteObject(hMemDC);

        HDC hdc = GetDC(hWnd); //기존DC얻고
        GetClientRect(hWnd, &memDCRect); //기존클라(비트맵) 크기 받아와서
        hMemDCBitMap = CreateCompatibleBitmap(hdc, memDCRect.right, memDCRect.bottom); //기존 속성과, 크기 넣어서 비트맵생성
        hMemDC = CreateCompatibleDC(hdc); //새로운 dc도 생성
        ReleaseDC(hWnd, hdc); //핸들얻은거 반환해주고
        hMemDCBitMapOld = (HBITMAP)SelectObject(hMemDC, hMemDCBitMap); //새로만든dc와 새로만든 비트맵 연결

        break;
    }
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// 정보 대화 상자의 메시지 처리기입니다.
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}
void RenderGrid(HDC hdc)
{
    HPEN hOldPen = (HPEN)SelectObject(hdc, hGridPen);
    for (int i = 0; i <= GRID_HEIGHT; i++)
    {
        MoveToEx(hdc, 0, i * gridSize, NULL);
        LineTo(hdc, GRID_WIDTH * gridSize, i * gridSize);
    }
    for (int i = 0; i <= GRID_WIDTH; i++)
    {
        MoveToEx(hdc, i * gridSize, 0, NULL);
        LineTo(hdc, i * gridSize, GRID_HEIGHT * gridSize);
    }
    SelectObject(hdc, hOldPen);
}


void PrintMyTree(HDC hdc, MyRBT* bst)
{
    DWORD x = 0; //클라의 x위치에 자신을 그리면 된다.
    DWORD y = 0; //클라의 y위치에 자신을 그리면 된다.
    PrintNode(hdc, bst->_root, x, y);

}
// x랑 y는 자기노드를 어디에 그릴지, cx랑 cy는 선긋기위해 부모노드한테 자식의위치 전달
void PrintNode(HDC hdc, Node* node, DWORD& x, DWORD& y, DWORD* cx, DWORD* cy)
{
    if (node == nullptr)
    {
        // int pixelX = standard_x * gridSize;
        // int pixelY = y * gridSize;
        // WCHAR textKey[10] = L"N";
        // Rectangle(hdc, pixelX, pixelY, pixelX + gridSize + 2, pixelY + gridSize + 2);
        // TextOut(hdc, pixelX + gridSize / 2, pixelY + gridSize / 2, textKey, wcslen(textKey));
        //x++;
        y -= 2;
        return;
    }


    DWORD pcx, pcy; //클라상에서 자식노드의 좌표 얻어오는용 변수 

    //left자식 출력
    y += 2;
    PrintNode(hdc, node->_left, x, y, &pcx, &pcy);

    //left자식에게 선긋기
    if (node->_left != nullptr)
    {
        MoveToEx(hdc, x * gridSize + gridSize / 2, y * gridSize + gridSize / 2, NULL);
        LineTo(hdc, pcx * gridSize + gridSize / 2, pcy * gridSize + gridSize / 2);
    }

    //레드 블랙에 따른 브러쉬선택
    DeleteObject(hTileBrush);
    if (node->_color == node->BLACK)
        hTileBrush = CreateSolidBrush(RGB(0, 0, 0));
    else hTileBrush = CreateSolidBrush(RGB(255, 0, 0));
    HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hTileBrush);

    //노드 그리기
    int pixelX = x * gridSize;
    int pixelY = y * gridSize;
    WCHAR textKey[10];
    textKey[0] = 0;
    swprintf_s(textKey, L"%d", node->_key);
    Rectangle(hdc, pixelX, pixelY, pixelX + gridSize + 2, pixelY + gridSize + 2);
    TextOut(hdc, pixelX + gridSize / 2, pixelY + gridSize / 2, textKey, wcslen(textKey));
    DWORD retX = x; //자신노드 x좌표 기록
    DWORD retY = y; //자신노드 y좌표 기록
    x++; //다음 노드 그릴곳

    //브러쉬 교체
    SelectObject(hdc, hOldBrush);

    //right자식 출력
    y += 2;
    PrintNode(hdc, node->_right, x, y, &pcx, &pcy);

    //right자식에게 선긋기
    if (node->_right != nullptr)
    {
        MoveToEx(hdc, retX * gridSize + gridSize / 2, y * gridSize + gridSize / 2, NULL);
        LineTo(hdc, pcx * gridSize + gridSize / 2, pcy * gridSize + gridSize / 2);
    }

    //부모에게 나의 위치 전달
    if (cx != nullptr && cy != nullptr)
    {
        *cx = retX;
        *cy = retY;
    }

    y -= 2;
    return;
}
