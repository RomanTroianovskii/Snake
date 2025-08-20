// SnakeWinapi.cpp : Определяет точку входа для приложения.
//

#include "framework.h"
#include "SnakeForPortfolio.h"
#include "Snake.h"
#include <pthread.h>
#include<windows.h>
#define _CRT_SECURE_NO_WARNINGS


#define MAX_LOADSTRING 100

int destroyed = 0;

int sizeUpdatePoints = 0;
int isPainted = 0;

int snakeSize = 3;
ScreenSize size;

SnakeCube snake[8096];
UpdatePoint updatePoints[8096];
Point snack;
HWND HWnd;

HINSTANCE hInst;                                
WCHAR szTitle[MAX_LOADSTRING];                 
WCHAR szWindowClass[MAX_LOADSTRING];            

ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

int score = 0;

void SetDefaultSankePosition()
{

    snakeSize = 3;
    snake[0].position.x = 2;
    snake[0].position.y = 0;
    snake[0].direction = 2;

    snake[1].position.x = 1;
    snake[1].position.y = 0;
    snake[1].direction = 2;

    snake[2].position.x = 0;
    snake[2].position.y = 0;
    snake[2].direction = 2;
}


int CheckCoord(Point p)
{
    for (size_t i = 0; i < sizeUpdatePoints; i++)
    {
        if (updatePoints[i].position.x == p.x && updatePoints[i].position.y == p.y) 
        {
            return 0;
        }
    }
    return 1;
}

int DrawScore()
{
    RECT rect;
    GetClientRect(HWnd, &rect);
    InvalidateRect(HWnd, &rect, FALSE);

    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(HWnd, &ps);

    char text[50] = { '\0' };
    _itoa_s(score, text, 50, 10);

    TextOutA(hdc, 200, 10, text, strlen(text));
    TextOutA(hdc, 0, 10, "Score: ", 6);

    EndPaint(HWnd, &ps);
}

int CheckFirst()
{
    for (size_t i = 1; i < snakeSize; i++)
    {
        if (snake[0].position.x == snake[i].position.x && snake[0].position.y == snake[i].position.y) {
            return 0;
        }
    }

    return 1;
}
void Update()
{
    while (1)
    {
        if (destroyed)
        {
            return;
        }
        RECT rect;
        GetClientRect(HWnd, &rect);
        InvalidateRect(HWnd, &rect, FALSE);
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(HWnd, &ps);

        int eated = 0;
        DrawCube(hdc, snack.x, snack.y, RGB(49, 225, 125));

        DrawCube(hdc, snake[snakeSize-1].position.x, snake[snakeSize-1].position.y, RGB(255, 255, 255));
        for (size_t i = 0; i < snakeSize; i++)
        {
           UpdateCubeReturn result = UpdateCube(&(snake[i]), size, updatePoints, (i == snakeSize - 1) ? 1 : 0, &sizeUpdatePoints, snack);
           if (!result.continueGame)
           {

               MessageBox(HWnd, L"You lose =(", L"The End", NULL);
               score = 0;
               SetDefaultSankePosition();
               sizeUpdatePoints = 0;
               
           }

           if (result.snackEated == 1)
           {
               eated = 1;
           }
        }

        if (!CheckFirst())
        {
            MessageBox(HWnd, L"You lose =(", L"The End", NULL);
            score = 0;
            SetDefaultSankePosition();
            sizeUpdatePoints = 0;
        }

        if (eated)
        {
            score++;
            DrawScore();
            snack.x = rand() % (int)(size.x_max / 16);
            snack.y = rand() % (int)(size.y_max / 16);

            snake[snakeSize].direction = snake[snakeSize - 1].direction;
            snake[snakeSize].position.x = snake[snakeSize - 1].position.x;
            snake[snakeSize].position.y = snake[snakeSize - 1].position.y;
            switch (snake[snakeSize - 1].direction)
            {
            case 1:
                snake[snakeSize].position.y += 1;
                break;
            case 2:
                snake[snakeSize].position.x -= 1;
                break;
            case 3:
                snake[snakeSize].position.y -= 1;
                break;
            case 4:
                snake[snakeSize].position.x += 1;
                break;
            default:
                break;
            }
            snakeSize++;
        }



        DrawCube(hdc, snake[0].position.x, snake[0].position.y, RGB(0, 0, 0));
        if (CheckCoord(snake[0].position))
        {
            if (GetAsyncKeyState(37) && snake[0].direction != 4 && snake[0].direction != 2)
            {
                ++sizeUpdatePoints;
                updatePoints[sizeUpdatePoints - 1].newDirection = 4;
                snake[0].direction = 4;

                updatePoints[sizeUpdatePoints - 1].position.x = snake[0].position.x;
                updatePoints[sizeUpdatePoints - 1].position.y = snake[0].position.y;

            }
            if (GetAsyncKeyState(38) && snake[0].direction != 1 && snake[0].direction != 3)
            {
                ++sizeUpdatePoints;
                updatePoints[sizeUpdatePoints - 1].newDirection = 1;
                snake[0].direction = 1;

                updatePoints[sizeUpdatePoints - 1].position.x = snake[0].position.x;
                updatePoints[sizeUpdatePoints - 1].position.y = snake[0].position.y;
            }

            if (GetAsyncKeyState(39) && snake[0].direction != 4 && snake[0].direction != 2)
            {
                ++sizeUpdatePoints;
                updatePoints[sizeUpdatePoints - 1].newDirection = 2;
                snake[0].direction = 2;

                updatePoints[sizeUpdatePoints - 1].position.x = snake[0].position.x;
                updatePoints[sizeUpdatePoints - 1].position.y = snake[0].position.y;
            }
            if (GetAsyncKeyState(40) && snake[0].direction != 3 && snake[0].direction != 1)
            {
                ++sizeUpdatePoints;
                updatePoints[sizeUpdatePoints - 1].newDirection = 3;
                snake[0].direction = 3;

                updatePoints[sizeUpdatePoints - 1].position.x = snake[0].position.x;
                updatePoints[sizeUpdatePoints - 1].position.y = snake[0].position.y;
            }
        }


        Sleep(200);
        EndPaint(HWnd, &ps);
    }
}


int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                        _In_opt_ HINSTANCE hPrevInstance,
                        _In_ LPWSTR    lpCmdLine,
                        _In_ int       nCmdShow)
{
    srand(time(0));
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);


    SetDefaultSankePosition();


    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_SNAKEFORPORTFOLIO, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_SNAKEFORPORTFOLIO));

    MSG msg;
    
    pthread_t thread;

    pthread_create(&thread, NULL, Update, NULL);

    while (GetMessage(&msg, NULL, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    pthread_join(thread, NULL);
    return (int) msg.wParam;
}



//
// 
//  ФУНКЦИЯ: MyRegisterClass()
//
//  ЦЕЛЬ: Регистрирует класс окна.
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDC_SNAKEFORPORTFOLIO));
    wcex.hCursor        = LoadCursor(NULL, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_SNAKEFORPORTFOLIO);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

//
//   ФУНКЦИЯ: InitInstance(HINSTANCE, int)
//
//   ЦЕЛЬ: Сохраняет маркер экземпляра и создает главное окно
//
//   КОММЕНТАРИИ:
//
//        В этой функции маркер экземпляра сохраняется в глобальной переменной, а также
//        создается и выводится главное окно программы.
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
    hInst = hInstance; 

    HWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, NULL, NULL, hInstance, NULL);

    if (!HWnd)
    {
        return FALSE;
    }

    ShowWindow(HWnd, nCmdShow);
    UpdateWindow(HWnd);

    return TRUE;
}

//
//  ФУНКЦИЯ: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  ЦЕЛЬ: Обрабатывает сообщения в главном окне.
//
//  WM_COMMAND  - обработать меню приложения
//  WM_PAINT    - Отрисовка главного окна
//  WM_DESTROY  - отправить сообщение о выходе и вернуться
//
//
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    RECT desktop;
    HWND hDesktop;

    switch (message)
    {
    case WM_SIZE:
        hDesktop = GetDesktopWindow();
        GetWindowRect(hDesktop, &desktop);
        size.x_max = desktop.right;
        size.y_max = desktop.bottom;

        snack.x = rand() % (int)(size.x_max / 16);
        snack.y = rand() % (int)(size.y_max / 16);
        break;
    case WM_COMMAND:
        {
            int wmId = LOWORD(wParam);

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
    case WM_PAINT:
        {
            RECT rect;
            GetClientRect(hWnd, &rect);
            InvalidateRect(hWnd, &rect, TRUE);
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);
            for (size_t i = 0; i < snakeSize; i++)
            {
                DrawCube(hdc, snake[i].position.x, snake[i].position.y, RGB(0, 0, 0));
            }
            EndPaint(hWnd, &ps);

            DrawScore();
        }
        break;
    case WM_DESTROY:
        destroyed = 1;
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}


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
