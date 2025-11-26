#include <graphics.h>
#include <conio.h>
#include <cmath>
#include<vector>
#include<algorithm>
#define HEIGHT 480
#define WIDTH 640
#define ORANGE BGR(0xFE9900)

const float k = 240.0f; //����
const float pi = 3.141592653589793;
const float angle_step = 1.0f * pi / 180.0f;
const float moveSpeed = 5.f;
float rotate_angle_z = 0.0f;
float rotate_angle_x = 0.0f;
struct POINT3D {
    float x, y, z;
};

POINT pointMapping(POINT3D p) {
    if (p.y < 0) return { -1, -1 };
    float xProj = p.x;
    float yProj = p.y;
    xProj = k * (p.x / p.y) + 320; //divided by 0 but no problem O o 
    yProj = 240 - k * (p.z / p.y);

    xProj = max(0.0f, min(xProj, 640.0f));
    yProj = max(0.0f, min(yProj, 480.0f));

    return { (long)xProj, (long)yProj };
}
struct Rect {
    POINT3D p0, p1, p2, p3;
    COLORREF color;
};

// ���ӽ��潻��
POINT3D intersect(POINT3D p1, POINT3D p2) {
    float t = -p1.y / (p2.y - p1.y);
    POINT3D cross;
    cross.x = p1.x + t * (p2.x - p1.x);
    cross.y = 0.0f;
    cross.z = p1.z + t * (p2.z - p1.z);
    return cross;
}

void clipAndDraw(Rect rectangle) {
    POINT3D clipped[8];
    int count = 0;
    POINT3D rect[4] = { rectangle.p0,rectangle.p1,rectangle.p2,rectangle.p3 };
    for (int i = 0; i < 4; i++) {
        POINT3D p1 = rect[i];
        POINT3D p2 = rect[(i + 1) % 4];

        bool p1In = (p1.y >= 0);
        bool p2In = (p2.y >= 0);
        //1,�����㶼��y������
        if (p1In && p2In) {
            clipped[count++] = p1;
            clipped[count++] = p2;
        }
        //2,ֻ�и��㶼��y������
        else if (p1In || p2In) {
            POINT3D cross = intersect(p1, p2);
            if (p1In) {
                clipped[count++] = p1;
                clipped[count++] = cross;
            }
            else {
                clipped[count++] = cross;
                clipped[count++] = p2;
            }
        }
    }

    if (count > 0) {
        POINT3D unique[6];
        int uniqueCount = 0;
        for (int i = 0; i < count; i++) {
            if (i == 0 || clipped[i].x != clipped[i - 1].x || clipped[i].z != clipped[i - 1].z || clipped[i].y != clipped[i - 1].y) {
                unique[uniqueCount++] = clipped[i];
            }
        }
        POINT pts[6];
        for (int i = 0; i < uniqueCount; i++) {
            pts[i] = pointMapping(unique[i]);
        }
        if (uniqueCount >= 3) {
            solidpolygon(pts, uniqueCount);
        }
    }
}

// ��Z����ת
void rotate_z(POINT3D& p, float angle) {
    float cos_theta = cos(angle);
    float sin_theta = sin(angle);
    float x_new = p.x * cos_theta - p.y * sin_theta;
    float y_new = p.x * sin_theta + p.y * cos_theta;
    p.x = x_new;
    p.y = y_new;
}

// ��X����ת
void rotate_x(POINT3D& p, float angle) {
    float cos_theta = cos(angle);
    float sin_theta = sin(angle);
    float y_new = p.y * cos_theta - p.z * sin_theta;
    float z_new = p.y * sin_theta + p.z * cos_theta;
    p.y = y_new;
    p.z = z_new;
}

void drawBox(std::vector<Rect*>& box) {
    cleardevice();
    // ��depth�Ӵ�С����
    std::sort(box.begin(), box.end(), [](const Rect* a, const Rect* b) {
        return a->p0.y + a->p1.y + a->p2.y + a->p3.y > b->p0.y + b->p1.y + b->p2.y + b->p3.y;
    });
    for (Rect* r : box) {
        setfillcolor(r->color);
        clipAndDraw(*r);
    }
    FlushBatchDraw();
}

int main() {
    initgraph(WIDTH, HEIGHT);
    BeginBatchDraw();
    HWND hWnd = GetHWnd();
    SetWindowText(hWnd, L"cube");
    std::vector<Rect*> box;
    Rect rectangle1 = {
        {-120, 240, 120},
        {120, 240, 120},
        {120, 240, -120},
        {-120, 240, -120},
        WHITE
    };
    Rect rectangle2 = {
        {-120, 240, -120},
        {120, 240, -120},
        {120, 0, -120},
        {-120, 0, -120},
        GREEN
    };
    Rect rectangle3 = {
        {-120, 0, 120},
        {120, 0, 120},
        {120, 0, -120},
        {-120, 0, -120},
        YELLOW
    };
    Rect rectangle4 = {
        {-120, 240, 120},
        {120, 240, 120},
        {120, 0, 120},
        {-120, 0, 120},
        BLUE
    };
    Rect rectangle5 = {
        {120, 0, 120},
        {120, 240, 120},
        {120, 240, -120},
        {120, 0, -120},
        ORANGE
    };
    Rect rectangle6 = {
        {-120, 0, 120},
        {-120, 240, 120},
        {-120, 240, -120},
        {-120, 0, -120},
        RED
    };
    box.push_back(&rectangle1);
    box.push_back(&rectangle2);
    box.push_back(&rectangle3);
    box.push_back(&rectangle4);
    box.push_back(&rectangle5);
    box.push_back(&rectangle6);
    drawBox(box);
    ExMessage m;
    while (true) {
        // ������������Ϣ����
        while (peekmessage(&m, EX_MOUSE | EX_KEY)) {
            if (m.message == WM_KEYDOWN && m.vkcode == VK_ESCAPE) {
                closegraph();
                return 0;
            }
        }

        // ʵʱ������а���״̬
        bool isWPressed = GetAsyncKeyState('W') & 0x8000;
        bool isSPressed = GetAsyncKeyState('S') & 0x8000;
        bool isAPressed = GetAsyncKeyState('A') & 0x8000;
        bool isDPressed = GetAsyncKeyState('D') & 0x8000;
        bool isRightPressed = GetAsyncKeyState(VK_RIGHT) & 0x8000;
        bool isLeftPressed = GetAsyncKeyState(VK_LEFT) & 0x8000;
        bool isUpPressed = GetAsyncKeyState(VK_UP) & 0x8000;
        bool isDownPressed = GetAsyncKeyState(VK_DOWN) & 0x8000;
        bool isUpwardPressed = GetAsyncKeyState('T') & 0x8000;
        bool isDownwardPressed = GetAsyncKeyState('G') & 0x8000;

        // �����ƶ�
        bool moved = false;
        if (isWPressed) {
            for (Rect* r : box) {
                POINT3D* rect[4] = { &r->p0,&r->p1,&r->p2,&r->p3 };
                for (int i = 0; i < 4; i++) rect[i]->y -= moveSpeed;
            }
            moved = true;
        }
        if (isSPressed) {
            for (Rect* r : box) {
                POINT3D* rect[4] = { &r->p0,&r->p1,&r->p2,&r->p3 };
                for (int i = 0; i < 4; i++) rect[i]->y += moveSpeed;
            }
            moved = true;
        }
        if (isAPressed) {
            for (Rect* r : box) {
                POINT3D* rect[4] = { &r->p0,&r->p1,&r->p2,&r->p3 };
                for (int i = 0; i < 4; i++) rect[i]->x += moveSpeed;
            }
            moved = true;
        }
        if (isDPressed) {
            for (Rect* r : box) {
                POINT3D* rect[4] = { &r->p0,&r->p1,&r->p2,&r->p3 };
                for (int i = 0; i < 4; i++) rect[i]->x -= moveSpeed;
            }
            moved = true;
        }

        if (isUpwardPressed) {
            for (Rect* r : box) {
                POINT3D* rect[4] = { &r->p0,&r->p1,&r->p2,&r->p3 };
                for (int i = 0; i < 4; i++) rect[i]->z += moveSpeed;
            }
            moved = true;
        }

        if (isDownwardPressed) {
            for (Rect* r : box) {
                POINT3D* rect[4] = { &r->p0,&r->p1,&r->p2,&r->p3 };
                for (int i = 0; i < 4; i++) rect[i]->z -= moveSpeed;
            }
            moved = true;
        }
        // ������ת
        if (isRightPressed) {
            for (Rect* r : box) {
                POINT3D* rect[4] = { &r->p0,&r->p1,&r->p2,&r->p3 };
                for (int i = 0; i < 4; i++) rotate_z(*rect[i], angle_step);
            }
            moved = true;
        }
        if (isLeftPressed) {
            for (Rect* r : box) {
                POINT3D* rect[4] = { &r->p0,&r->p1,&r->p2,&r->p3 };
                for (int i = 0; i < 4; i++) rotate_z(*rect[i], -angle_step);
            }
            moved = true;
        }
        if (isUpPressed) {
            for (Rect* r : box) {
                POINT3D* rect[4] = { &r->p0,&r->p1,&r->p2,&r->p3 };
                for (int i = 0; i < 4; i++) rotate_x(*rect[i], -angle_step);
            }
            moved = true;
        }
        if (isDownPressed) {
            for (Rect* r : box) {
                POINT3D* rect[4] = { &r->p0,&r->p1,&r->p2,&r->p3 };
                for (int i = 0; i < 4; i++) rotate_x(*rect[i], +angle_step);
            }
            moved = true;
        }

        // ˢ�»���
        if (moved) {
            drawBox(box);
        }

        Sleep(10); // ����֡��
    }
    closegraph();
    return 0;
}