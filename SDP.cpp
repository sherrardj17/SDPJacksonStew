#include <FEHLCD.h>
#include <FEHImages.h>
#include <windows.h>
#include <FEHUtility.h>
#include <FEHRandom.h>
#include <math.h>

FEHImage Backgroundimg;
FEHImage Cannonimg;
FEHImage Bulletimg;
FEHImage Logoimg;
FEHImage PlayButtonsimg;
FEHImage Quitimg;
FEHImage SmallBlock;
FEHImage MedBlock;
FEHImage BigBlock;
FEHImage Homeimg;
FEHImage Shopimg;

void startscreen()
{
    Backgroundimg.Draw(0,0);

    Logoimg.Draw(95,0);

    PlayButtonsimg.Draw(90,110);

    Quitimg.Draw(10,210);
}

int gameovermenu()
{
    float x, y;

    LCD.SetFontColor(RED);
    LCD.DrawRectangle(20, 70, 270, 120);
    LCD.SetFontColor(BLACK);
    LCD.FillRectangle(21, 71, 268, 118);

    LCD.SetFontColor(RED);

    LCD.WriteAt("Game Over", 110, 85);


    LCD.DrawRectangle(35, 140, 130, 30);
    LCD.WriteAt("Play Again", 43, 148);

    LCD.DrawRectangle(185, 140, 90, 30);
    LCD.WriteAt("Menu", 205, 148);

    LCD.Update();

    while(1)
    {
        if(LCD.Touch(&x,&y))
        {
            //play
            if (x>=35 && x<=165 && y>=140 && y<=170)
            {
                 while(LCD.Touch(&x,&y));
                return 1;
            }

            //main menu
            else if (x>=185 && x<=275 && y>=140 && y<=170)
            {
                while(LCD.Touch(&x,&y));
                return 0;
            }

            else if (x>=259 && x<=315 && y>=30 && y<=50)
            {
                return 2;
            }
        }
    }
}
void startgame()
{
    Backgroundimg.Draw(0,0);

    Cannonimg.Draw(0,160);

    Homeimg.Draw(260,5); //generate home image
    
    Shopimg.Draw(260,30); //generate shop image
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
    Cannon_speed = 6.0;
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

        

        Cannonimg.Draw(cx,cy);
}

class bullet
{
    public:
        bullet();
        void shootbullet(float , float );
        void movebullet();
        float bx[10000], by[10000], power;
        int count, bulletnum, bulletfirecount;
    private:
        float Bullet_speed, number;
};

bullet::bullet()
{
    bulletnum = -1;
    count=0;
    Bullet_speed=4.0;
    power=1.0;
    number=1.0;
    bulletfirecount = 1;
};

void bullet::shootbullet(float Cannon_y, float Cannon_x)
{
        if (bulletnum >= 10000)
        {
            return;
        }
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
        if (by[bulletnum-i] > 0)
        {
            by[bulletnum-i] -= Bullet_speed;
            Bulletimg.Draw(bx[bulletnum-i], by[bulletnum-i]);
        }
    }
}

class Coin
{
    public:
        Coin();
        void makecoin(float x, float y);
        void movecoin();
        void collect(float cannonx, float cannony, int *coins);
        
        float coinx[1000];
        float coiny[1000];
        int active[1000];
        int count;
};

Coin::Coin()
{
    count = 0;
}

void Coin::makecoin(float x, float y)
{
    coinx[count] = x;
    coiny[count] = y;
    active[count] = 1;
    count ++;
}

void Coin::movecoin()
{
    LCD.SetFontColor(YELLOW);
    for (int i = 0; i<count; i++)
    {
        if (active[i])
        {
            if (coiny[i] < 195) //falls
            {
                coiny[i] += 3;
            }
            else //stops falling when it hits the ground
            {
                coiny[i] = 195;
            }

            LCD.FillCircle(coinx[i], coiny[i], 5);
        }
    }
}

void Coin::collect(float cannonx, float cannony, int *coins)
{
    for (int i = 0; i<count; i++)
    {
        if (active[i])
        {
            if (abs(coinx[i] - cannonx) < 30 && abs(coiny[i] - cannony) < 40)
            {
                active[i] = 0;
                (*coins) ++;
            }
        }
    }
}
Coin MyCoins;

class Block
{
    public:
        Block();
        void moveblock();
        void makeblock();
        void hurtblock(int power, int bulletcount, float bx[], float by[], int *Score);
        void blockbounce();
        int cannon_die(float cy, float cx, int bulletcount);
        float blkx[10000], blky[10000];
        int blknumber, blksize[10000], blkhealth[10000], count, blockstrength;
    private:
        float blkspeedx[10000], xspeed, blkaccel, blkspeedy[10000];
        int LorR, idx;
};

Block::Block()
{
    blknumber=-1;
    count = 0;
    xspeed=1.0;
    blkaccel = .1;
    idx = 0;
    blockstrength = 1;
};

void Block::makeblock()
{
    if(blknumber >= 999)
    {
        return;
    }

    blknumber+=1;
    blky[blknumber] = Random.RandInt() % 10;

    blksize[blknumber] = Random.RandInt() % 5;

    if (blksize[blknumber] == 0 || blksize[blknumber] == 1)
    {
        blksize[blknumber] = 0;
    }

    else if (blksize[blknumber] == 2 || blksize[blknumber] == 3)
    {
        blksize[blknumber] = 1;
    }

    else if (blksize[blknumber] == 4)
    {
        blksize[blknumber] = 2;
    }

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
        blkhealth[blknumber] = 2 * blockstrength;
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
        blkhealth[blknumber] = 4 * blockstrength;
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
        blkhealth[blknumber] = 8 * blockstrength;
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
                LCD.SetFontColor(BLACK);
                LCD.WriteAt(blkhealth[idx], blkx[idx]+7, blky[idx]+5);
            }

            else if (blksize[idx] == 1)
            {
                MedBlock.Draw(blkx[idx], blky[idx]);
                LCD.SetFontColor(BLACK);
                LCD.WriteAt(blkhealth[idx], blkx[idx]+20, blky[idx]+8);
            }

            else if (blksize[idx] == 2)
            {
                BigBlock.Draw(blkx[idx], blky[idx]);
                LCD.SetFontColor(BLACK);
                LCD.WriteAt(blkhealth[idx], blkx[idx]+22, blky[idx]+20);
            }
        }
    }
}

void Block::hurtblock(int power, int bulletcount, float bx[], float by[], int *Score)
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

                        if(blkhealth[idx] <= 0)
                            {
                                MyCoins.makecoin(blkx[idx], blky[idx]);
                                blkhealth[idx] = 0;
                            }
                            
                        by[j] = -50;
                        (*Score) += 1;
                    }
                }
                
                if (blksize[idx] == 1)
                {
                    if (bx[j]>=blkx[idx] && bx[j]<=blkx[idx]+50 && by[j]>=blky[idx] && by[j]<=blky[idx]+50)
                    {
                        blkhealth[idx] -= power;
                        if(blkhealth[idx] <= 0)
                            {
                                MyCoins.makecoin(blkx[idx], blky[idx]);
                                blkhealth[idx] = 0;
                            }

                        by[j] = -50;
                        (*Score) += 1;
                        if (blkhealth[idx] <= 0)
                        {
                            blknumber += 2;
                            blksize[blknumber] = 0;
                            blksize[blknumber-1] = 0;
                            blkhealth[blknumber] = 2 * blockstrength;
                            blkhealth[blknumber-1] = 2 * blockstrength;
                            blky[blknumber] = blky[idx];
                            blky[blknumber-1] = blky[idx];
                            blkx[blknumber] = blkx[idx];
                            blkx[blknumber-1] = blkx[idx]+30;
                            blkspeedx[blknumber] = -xspeed;
                            blkspeedx[blknumber-1] = xspeed;
                            blkspeedy[blknumber] = 0;
                            blkspeedy[blknumber-1] = 0;
                            count += 2;
                        }
                    }
                }
                
                if (blksize[idx] == 2)
                {
                    if (bx[j]>=blkx[idx] && bx[j]<=blkx[idx]+75 && by[j]>=blky[idx] && by[j]<=blky[idx]+75)
                    {
                        blkhealth[idx] -= power;

                        if(blkhealth[idx] <= 0)
                            {
                                MyCoins.makecoin(blkx[idx], blky[idx]);
                                blkhealth[idx] = 0;
                            }

                        by[j] = -50;
                        (*Score) += 1;

                        if (blkhealth[idx] <= 0)
                        {
                            blknumber += 2;
                            blksize[blknumber] = 1;
                            blksize[blknumber-1] = 1;
                            blkhealth[blknumber] = 4 * blockstrength;
                            blkhealth[blknumber-1] = 4 * blockstrength;
                            blky[blknumber] = blky[idx];
                            blky[blknumber-1] = blky[idx];
                            blkx[blknumber] = blkx[idx];
                            blkx[blknumber-1] = blkx[idx]+30;
                            blkspeedx[blknumber] = -xspeed;
                            blkspeedx[blknumber-1] = xspeed;
                            blkspeedy[blknumber] = 0;
                            blkspeedy[blknumber-1] = 0;
                            count += 2;
                        }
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

            if (blky[idx] + height >= groundlocation && blkspeedy[idx]>0 && blkspeedy[idx] < 5)
            {
                blkspeedy[idx] = -5.5;
            }

            else if (blky[idx] + height >= groundlocation && blkspeedy[idx]> 5)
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

int Block::cannon_die(float cy, float cx, int bulletcount)
{
    for (int i = 0; i<count; i++)
    {
        idx = blknumber-i;
        if (blkhealth[idx]>0)
        {
            if (blksize[idx] == 0)
            {
                if (blkx[idx]<=cx+25 && blkx[idx]+30>=cx+25 && blky[idx]<=cy && blky[idx]+30>=cy)
                {
                    return 1;
                }
            }
            if (blksize[idx] == 1)
            {
                if (blkx[idx]<=cx+25 && blkx[idx]+50>=cx+25 && blky[idx]<=cy && blky[idx]+43>=cy)
                {
                    return 1;
                }
            }
            if (blksize[idx] == 2)
            {
                if (blkx[idx]<=cx+25 && blkx[idx]+58>=cx+25 && blky[idx]<=cy && blky[idx]+58>=cy)
                {
                    return 1;
                }
            }
        }
    }

    return 0;
}

class GameStats
{
    public:
        GameStats();
        void ingamestats();
        int Level, Score, Coins;
        int HighScore, MaxCoins;
        int Fireballs;
    
};

GameStats::GameStats()
{
    Level = 1;
    Score = 0;
    Coins = 0;
    Fireballs = 0;
    HighScore = 0;
    MaxCoins = 0;
}

void GameStats::ingamestats()
{
    LCD.SetFontColor(SCARLET);
    LCD.WriteAt("Level: ", 0, 0);
    LCD.WriteAt(Level, 84, 0);
    LCD.WriteAt("Score: ", 0, 15);
    LCD.WriteAt(Score, 84, 15);
    LCD.WriteAt("Coins: ", 0, 30);
    LCD.WriteAt(Coins, 84, 30);
}

int gohomemidgame()
{
    float x, y;
    if(LCD.Touch(&x,&y))
    {
        if (x>=259 && x<=315 && y>=5 && y<=25)
        {
            return 1;
        }
    }

    return 0;
}

void showstats( GameStats Stats)
{
     float x, y;
    LCD.SetBackgroundColor(BLACK);
    LCD.Clear();
    LCD.SetFontColor(SCARLET);
    LCD.WriteAt("Stats", 140, 0); //title

    LCD.SetFontColor(WHITE);
    LCD.WriteAt("High score: ", 20, 50); 
    LCD.WriteAt(Stats.HighScore, 180, 50);

    LCD.WriteAt("Max coins: ", 20, 80);
    LCD.WriteAt(Stats.MaxCoins, 180, 80);

      //back button
    LCD.DrawRectangle(10, 200, 60, 25);
    LCD.WriteAt("Back", 20, 205);

    LCD.Update();

    while(LCD.Touch(&x,&y));

    //using back button
    while(1)
    {
       
        if(LCD.Touch(&x,&y))
        {
             
            if (x>=10 && x<=70 && y>=200 && y<=225)
            {
                
                while(LCD.Touch(&x,&y));
                return;
            }
        }
    }
}

void showinstructions()
{
    float x, y;

    LCD.SetBackgroundColor(BLACK);
    LCD.Clear();
    LCD.SetFontColor(SCARLET);
    LCD.WriteAt("Instructions", 110, 0);//title

    //instructions
    LCD.SetFontColor(WHITE);
    LCD.WriteAt("Left Arrow to move Left", 20, 50);
    LCD.WriteAt("Right Arrow to move Right", 20, 67);
    LCD.WriteAt("Shoot blocks for score", 20, 84);
    LCD.WriteAt("Avoid getting hit", 20, 101);
    LCD.WriteAt("Level up gets harder", 20, 118);
    LCD.WriteAt("Break blocks for coins", 20, 135);
    LCD.WriteAt("For power-ups in shop", 20, 152);



       

    //back button
    LCD.DrawRectangle(10, 200, 60, 25);
    LCD.WriteAt("Back", 20, 205);

    LCD.Update();

    while(LCD.Touch(&x,&y));

    while(1)
    {
        
        if(LCD.Touch(&x,&y))
        {
            if (x>=10 && x<=70 && y>=200 && y<=225)
            {
                while(LCD.Touch(&x,&y));
                return;
                
            }
        }
    }

}

void showcredits()
{
    LCD.SetBackgroundColor(BLACK);
    LCD.Clear();
    LCD.SetFontColor(SCARLET);
    LCD.WriteAt("Credits", 140, 0);



    //credits
    LCD.SetFontColor(WHITE);
    LCD.WriteAt("Created by:", 110, 50); 
    LCD.WriteAt("Stew Christophel", 20, 75);
    LCD.WriteAt("Jackson Sherrard", 20, 95);
    
    //back button
    LCD.DrawRectangle(10, 200, 60, 25);
    LCD.WriteAt("Back", 20, 205);

    LCD.Update();

    float x, y;

    while(1)
    {
       
     

        if(LCD.Touch(&x,&y))
        {
            if (x>=10 && x<=70 && y>=200 && y<=225)
            {
                while(LCD.Touch(&x,&y));
                return;
            }
        }
    }
}

void shop(GameStats *Stats, bullet *b1, float *fire_rate)
{
    float x, y;

    LCD.SetBackgroundColor(BLACK);
    LCD.Clear();
    LCD.SetFontColor(SCARLET);
    LCD.WriteAt("Shop", 130, 10);

    LCD.WriteAt("Coins: ", 20, 40);
    LCD.WriteAt(Stats->Coins, 100, 40);

    //shop items
    LCD.SetFontColor(WHITE);
    LCD.DrawRectangle(20,80,174,24);
    LCD.WriteAt("+1 Damage (10)",22,82);
    LCD.DrawRectangle(20,130,208,24);
    LCD.WriteAt("+1 Fire Rate (10)",22,132);

    //back button
    LCD.DrawRectangle(10, 200, 54, 24);
    LCD.WriteAt("Back", 12, 202);

    LCD.Update();


    while(1)
    {
        if(LCD.Touch(&x,&y))
        {
            //buy +1 damage
            if (x>=20 && x<=200 && y>=80 && y<=105)
            {
                if (Stats->Coins >= 10)
                {
                    Stats->Coins -= 10;
                    b1->power += 1;
                    
                    shop(Stats, b1, fire_rate);//redraw shop to update coins and power

                   return;
                }
            }

            //buy fireball
            if (x>=20 && x<=200 && y>=130 && y<=155)
            {
                if (Stats->Coins >= 10)
                {
                    Stats->Coins -= 10;
                    *fire_rate /= 1.5;
                    
                     shop(Stats, b1, fire_rate);
                      return;
                }
            }

            //back button
            if (x>=10 && x<=70 && y>=200 && y<=225)
            {
                while(LCD.Touch(&x,&y));
                return;
            }
        }
        if(LCD.Touch(&x,&y))//back button
        {
            if (x>=10 && x<=70 && y>=200 && y<=225)
            {
                while(LCD.Touch(&x,&y));
                return;
            }
        }
    }
}

int openshop(){
    
    float x, y;
    
    
        if(LCD.Touch(&x,&y))
        {
            if (x>=259 && x<=315 && y>=30 && y<=50)
            {
                return 1;
            }
        }
    return 0;
}


int main()
{
    Cannon MyCannon;
    bullet b1;
    Block blk;
    GameStats Stats;
    Backgroundimg.Open("Background.png");
    Bulletimg.Open("Bullet.png");
    Homeimg.Open("Home.png");
    Shopimg.Open("Shop.png");
    SmallBlock.Open("SmallBlock.png");
    MedBlock.Open("MedBlock.png");
    BigBlock.Open("BigBlock.png");
    Cannonimg.Open("Cannon.png");
    Quitimg.Open("Quit.png"); 
    PlayButtonsimg.Open("PlayButtons.png");
    Logoimg.Open("Logo.png");
    
    float fire_rate=1, n = fire_rate, x, y, spawn_timer = 0.0, spawn_rate = 2.0;
    int home = 0, bulletcountcounter = 0, lastscore = 0;
    int levelUpFrames = 0;
    
    
        startscreen();
        
        while(1)
        {
            if(LCD.Touch(&x,&y))
            {
                if (x>=110 && x<=210 && y>=110 && y<=130)
                {
                    startgame();

                    while(1)
                    {
                        Backgroundimg.Draw(0,0);
                        Homeimg.Draw(260,5);
                        Shopimg.Draw(260,30);

                        if(levelUpFrames > 0)
                        {
                            if (levelUpFrames%2 == 0)
                            {
                                LCD.SetFontColor(SCARLET);
                                LCD.WriteAt("LEVEL UP!", 110, 100);
                            }
                            levelUpFrames--;
                        }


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

                        blk.hurtblock(b1.power, b1.count, b1.bx, b1.by, &Stats.Score);

                        MyCoins.movecoin();

                        blk.blockbounce();

                        Stats.ingamestats();

                        int die = blk.cannon_die(MyCannon.cy, MyCannon.cx, b1.count);

                        if (die == 1)
                        {
                            //checks for max score
                            if (Stats.Score > Stats.HighScore)
                            {
                                Stats.HighScore = Stats.Score;
                            }
                            //checks for max coins
                            if (Stats.Coins > Stats.MaxCoins)
                            {      
                                Stats.MaxCoins = Stats.Coins;
                            }

                            int option = gameovermenu();
                            if (option == 1)
                            {
                                int lastblkstrength = blk.blockstrength;
                                int lastpower = b1.power;
                                
                                
                                //recreate bullets, blocks, and cannon
                                MyCannon = Cannon();
                                b1 = bullet();
                                MyCoins = Coin();
                                blk = Block();
                                //reset stats

                                blk.blockstrength = lastblkstrength;
                                b1.power = lastpower;

                                startgame();
                                Stats.Score = 0;
                                lastscore = 0;
                                bulletcountcounter = 0;
                                b1.bulletfirecount = 1;
                            }
                            else if (option == 0)
                            {
                                startscreen();
                                break;
                            }
                            else if (option == 2)
                            {
                                shop(&Stats, &b1, &fire_rate);

                                startgame();

                                while(LCD.Touch(&x,&y));
                            }
                        }

                                                

                        MyCoins.collect(MyCannon.cx, MyCannon.cy, &Stats.Coins);

                        home = gohomemidgame();


                        if(openshop())
                        {
                                shop(&Stats, &b1, &fire_rate);

                                startgame();

                                while(LCD.Touch(&x,&y));
                        }
                        
                        

                        if (Stats.Score-lastscore >= 25 * pow(1.5, Stats.Level - 1))
                        {
                            Stats.Level += 1;
                            lastscore = Stats.Score;
                            LCD.SetFontColor(SCARLET);
                            LCD.WriteAt("Level Up!", 120, 100);
                            
                            levelUpFrames = 100;
                                                        
                            spawn_rate *= 0.75;

                            blk.blockstrength += 1;
                        
                            bulletcountcounter += 1;

                            if (bulletcountcounter == 5)
                            {
                                b1.bulletfirecount += 1;
                            }
                        }

                        
                        n += .1;
                        spawn_timer +=  .02;

                        if (home == 1)
                        {
                            startscreen();
                            break;
                        }
                        
                        
                        
                    }
                }
                
                else if (x>=110 && x<=210 && y>=140 && y<=160)
                {
                    showstats(Stats);
                    startscreen();
                }

                else if (x>=110 && x<=210 && y>=170 && y<=190)
                {
                    showinstructions();
                    startscreen();
                }

                else if (x>=110 && x<=210 && y>=200 && y<=220)
                {
                    showcredits();
                    startscreen();
                }

                else if (x >= 10 && x <= 72 && y >= 210 && y <= 236) //quit button
                {
                    return 0;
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
