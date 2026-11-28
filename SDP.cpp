#include <FEHLCD.h>
#include <FEHImages.h>
#include <windows.h>
#include <FEHUtility.h>

int main()
{
    float cx = 0.0, cy=160;
    FEHImage Background;
    FEHImage Cannon;
    Background.Open("Background.png");
    Background.Draw(0,0);

    Cannon.Open("Cannon.png");
    Cannon.Draw(cx,cy);

    while(1)
    {
        if (GetAsyncKeyState(VK_RIGHT))
        {
            cx += 3;
        }
        else if (GetAsyncKeyState(VK_LEFT))
        {
            cx -= 3;
        }

        if (cx<-1)
        {
            cx=-1;
        }
        else if (cx>275)
        {
            cx=275;
        }

        Background.Draw(0,0);

        Cannon.Draw(cx,cy);

        Sleep(.001);
    }
    while (1) 
    {
        LCD.Update();
        // Never end
    }
    return 0;
}


