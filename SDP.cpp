#include <FEHLCD.h>
#include <FEHImages.h>
#include <windows.h>
#include <FEHUtility.h>
#include <FEHRandom.h>

FEHImage Backgroundimg;
FEHImage Cannonimg;
FEHImage Bulletimg;
FEHImage Logoimg;
FEHImage PlayButtonsimg;
FEHImage SmallBlock;
FEHImage MedBlock;
FEHImage BigBlock;

void startscreen()
{
    Backgroundimg.Open("Background.png");
    Backgroundimg.Draw(0,0);

    Logoimg.Open("Logo.png");
    Logoimg.Draw(95,0);

    PlayButtonsimg.Open("PlayButtons.png");
    PlayButtonsimg.Draw(90,110);
}

void startgame()
{
    Backgroundimg.Open("Background.png");
    Backgroundimg.Draw(0,0);

    Cannonimg.Open("Cannon.png");
    Cannonimg.Draw(0,160);

    Bulletimg.Open("Bullet.png");
    SmallBlock.Open("SmallBlock.png");
    MedBlock.Open("MedBlock.png");
    BigBlock.Open("BigBlock.png");
};

class Cannon
{
    public:
        Cannon();
        void movecannon();
        float cx, cy;
    private:
        float Cannon_speed;
};

Cannon::Cannon()
{
    cx = 0.0;
    cy = 160;
    Cannon_speed = 3.0;
}

void Cannon::movecannon()
{
    if (GetAsyncKeyState(VK_RIGHT))
        {
            cx += Cannon_speed;
        }
        else if (GetAsyncKeyState(VK_LEFT))
        {
            cx -= Cannon_speed;
        }
        
        if (cx<-1)
        {
            cx=-1;
        }

        else if (cx>275)
        {
            cx=275;
        }

        Backgroundimg.Draw(0,0);

        Cannonimg.Draw(cx,cy);
}

class bullet
{
    public:
        bullet();
        void shootbullet(float , float );
        void movebullet();
        float bx[1000], by[1000], power;
        int count, bulletnum;
    private:
        float Bullet_speed, number;
};

bullet::bullet()
{
    bulletnum = -1;
    count=0;
    Bullet_speed=2.0;
    power=1.0;
    number=1.0;
};

void bullet::shootbullet(float Cannon_y, float Cannon_x)
{
    bulletnum+=1;
    bx[bulletnum] = Cannon_x+21;
    by[bulletnum] = Cannon_y-5;
    Bulletimg.Draw(bx[bulletnum], by[bulletnum]);
    count +=1;
}

void bullet::movebullet()
{
    for(int i=0; i<count; i++)
    {
        by[bulletnum-i] -= Bullet_speed;
        Bulletimg.Draw(bx[bulletnum-i], by[bulletnum-i]);
    }
}

class Block
{
    public:
        Block();
        void moveblock();
        void makeblock();
        void hurtblock(int power, int bulletcount, float bx[], float by[]);
        void blockbounce();
        int cannon_die(float cy, float cx);
        float blkx[1000], blky[1000];
        int blknumber, blksize[1000], blkhealth[1000], count;
    private:
        float blkspeedx[1000], xspeed, blkaccel, blkspeedy[1000];
        int LorR, idx;
};

Block::Block()
{
    blknumber=-1;
    count = 0;
    xspeed=.5;
    blkaccel = .05;
    idx = 0;
};

void Block::makeblock()
{
    blknumber+=1;
    blky[blknumber] = Random.RandInt() % 10;

    blksize[blknumber] = Random.RandInt() % 3;

    LorR = Random.RandInt() %2;

    if (blksize[blknumber] == 0)
    {
        if (LorR == 0)
        {
            blkx[blknumber] = 0;
            blkspeedx[blknumber] = xspeed;
        }
        else if (LorR == 1)
        {
            blkx[blknumber] = 270;
            blkspeedx[blknumber] = -xspeed;
        }

        SmallBlock.Draw(blkx[blknumber], blky[blknumber]);
        blkhealth[blknumber] = 2;
    }

    if (blksize[blknumber] == 1)
    {
        if (LorR == 0)
        {
            blkx[blknumber] = 0;
            blkspeedx[blknumber] = xspeed;
        }
        else if (LorR == 1)
        {
            blkx[blknumber] = 270;
            blkspeedx[blknumber] = -xspeed;
        }

        MedBlock.Draw(blkx[blknumber], blky[blknumber]);
        blkhealth[blknumber] = 4;
    }

    if (blksize[blknumber] == 2)
    {
        if (LorR == 0)
        {
            blkx[blknumber] = 0;
            blkspeedx[blknumber] = xspeed;
        }
        else if (LorR == 1)
        {
            blkx[blknumber] = 270;
            blkspeedx[blknumber] = -xspeed;
        }

        BigBlock.Draw(blkx[blknumber], blky[blknumber]);
        blkhealth[blknumber] = 8;
    }

    blkspeedy[blknumber]=0;

    count += 1;
}

void Block::moveblock()
{
    for (int i = 0; i<count; i++)
    {
        idx = blknumber - i;
        if (blkhealth[idx] > 0)
        {
            blkspeedy[idx] += blkaccel;
            blkx[idx] += blkspeedx[idx];
            blky[idx] += blkspeedy[idx];

            if (blksize[idx] == 0)
            {
                SmallBlock.Draw(blkx[idx], blky[idx]);
            }

            else if (blksize[idx] == 1)
            {
                MedBlock.Draw(blkx[idx], blky[idx]);
            }

            else if (blksize[idx] == 2)
            {
                BigBlock.Draw(blkx[idx], blky[idx]);
            }
        }
    }
}

void Block::hurtblock(int power, int bulletcount, float bx[], float by[])
{
    for (int i=0; i<count; i++)
    {
        idx = blknumber - i;

        if (blkhealth[idx]>0)
        {
            for (int j=0; j<bulletcount; j++)
            {
                if (blksize[idx] == 0)
                {
                    if (bx[j]>=blkx[idx] && bx[j]<=blkx[idx]+30 && by[j]>=blky[idx] && by[j]<=blky[idx]+30)
                    {
                        blkhealth[idx] -= power;
                        by[j] = -50;
                    }
                }
                
                if (blksize[idx] == 1)
                {
                    if (bx[j]>=blkx[idx] && bx[j]<=blkx[idx]+50 && by[j]>=blky[idx] && by[j]<=blky[idx]+50)
                    {
                        blkhealth[idx] -= power;
                        by[j] = -50;
                    }
                }
                
                if (blksize[idx] == 2)
                {
                    if (bx[j]>=blkx[idx] && bx[j]<=blkx[idx]+75 && by[j]>=blky[idx] && by[j]<=blky[idx]+75)
                    {
                        blkhealth[idx] -= power;
                        by[j] = -50;
                    }
                }              
            }
        }
    }
}

void Block::blockbounce()
{
    int height, width, groundlocation = 202, rightedge = 320 , leftedge = 0;
    for (int i=0; i<count; i++)
    {
        idx = blknumber - i;
        if (blkhealth[idx]>0)
        {
            if (blksize[idx] == 0)
            {
                width = 30;
                height = 30;
            }

            else if (blksize[idx] == 1)
            {
                width = 50;
                height = 43;
            }

            else if (blksize[idx] == 2)
            {    
                width = 58; 
                height = 58;
            }

            if (blky[idx] + height >= groundlocation && blkspeedy[idx]>0)
            {
                blkspeedy[idx] = -blkspeedy[idx];
            }

            if ((blkx[idx] <= leftedge && blkspeedx[idx] < 0) || (blkx[idx]+width >= rightedge && blkspeedx[idx] > 0))
            {
                blkspeedx[idx] = -blkspeedx[idx];
            }
        }
    }
}

/*int Block::cannon_die(float cy, float cx, int bulletcount)
{
    for (int i = 0; i<count; i++)
    {
        idx = blknumber-i;
        if (blkhealth[idx]>0)
        {
            for(int j=0; j<bulletcount; j++)
            {
                if (blkx[idx]<=)

            }
        }
    }

    return 0
}*/

int main()
{
    Cannon MyCannon;
    bullet b1;
    Block blk;
    float fire_rate=2.5;
    float n = fire_rate;
    float x,y;
    float spawn_timer = 0.0, spawn_rate = 2.0;
    
    startscreen();

    while(1)
    {
        if(LCD.Touch(&x,&y))
        {
            if (x>=110 && x<=210 && y>=110 & y<=130)
            {
                startgame();

                while(1)
                {
                    MyCannon.movecannon();

                    b1.movebullet();

                    if (n >= fire_rate)
                    {
                        b1.shootbullet(MyCannon.cy, MyCannon.cx);
                        n=0;
                    }

                    if (spawn_timer >= spawn_rate)
                    {
                        blk.makeblock();
                        spawn_timer = 0;
                    }

                    blk.moveblock();

                    blk.hurtblock(b1.power, b1.count, b1.bx, b1.by);

                    blk.blockbounce();

                    //int die = blk.cannon_die(MyCannon.cy, MyCannon.cx);

                    n += .1;
                    spawn_timer +=  .01;

                    Sleep(.001);
                }
            }
        }
    }

    while (1) 
    {
        LCD.Update();
        // Never end
    }
    return 0;
}

