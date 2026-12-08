// The library files that we are using
#include <FEHLCD.h>     // FEHLCD.h - for drawing to the screen
#include <FEHImages.h>  // FEHImages.h - for the image files
#include <windows.h>    // windows.h - for the keyboard input
#include <FEHUtility.h> // FEHUtility.h - for the sleep function
#include <FEHRandom.h>  // FEHRandom.h - for random number generation
#include <math.h>       // math.h - for the abs function
#include <FEHSound.h>   // FEHSound.h - for the sound files

// These are the image file declarations for the game.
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

// These are the sound file declarations for the game.
FEHSound home_music("home.wav");
FEHSound game_music("Action.wav");
FEHSound Dead_music("Dead.wav");
FEHSound Click("Click.wav");


//set min fire rate so game doesnt crash
const float MIN_FIRE_RATE = 0.15;

//function to draw the start screen
void startscreen()
{
    Backgroundimg.Draw(0,0);        //draw background image

    Logoimg.Draw(95,0);             //draw logo at top of screen
    
    PlayButtonsimg.Draw(90,110);    //draw play buttons

    Quitimg.Draw(10,210);           //draw quit button
}

//function to draw the game over menu
int gameovermenu()
{
    float x, y;
    
    //draw black background
    LCD.Clear();   
    LCD.SetBackgroundColor(BLACK);

    //end screen background
    LCD.SetFontColor(RED);
    LCD.DrawRectangle(20, 70, 280, 145);
    LCD.SetFontColor(BLACK);
    LCD.FillRectangle(21, 71, 278, 143);

    LCD.SetFontColor(RED);
    LCD.WriteAt("GAME OVER", 105, 85);

    //try again button
    LCD.DrawRectangle(35, 140, 130, 30);
    LCD.WriteAt("Try Again", 43, 148);

    //menu button
    LCD.DrawRectangle(185, 140, 90, 30);
    LCD.WriteAt("Menu", 205, 148);

    //shop button
    LCD.DrawRectangle(35, 180, 90, 30);
    LCD.WriteAt("Shop", 55, 188);

    //restart button
    LCD.DrawRectangle(145, 180, 130, 30);
    LCD.WriteAt("Restart", 165, 188);

    LCD.Update();

    //wait for user input and go to screen based on what they pressed
    while(1)
    {
        if(LCD.Touch(&x,&y))
        {
            //try again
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

            //restart
            else if (x>=145 && x<=275 && y>=180 && y<=210)
            {
                while(LCD.Touch(&x,&y));
                return 2; //returns 2 to indicate restart
            }
            else if (x>=35 && x<=125 && y>=180 && y<=210)
            {
                while(LCD.Touch(&x,&y));
                return 3; //returns 3 to indicate shop
            }
        }
    }
}

//function to draw the game screen
void startgame()
{
    Backgroundimg.Draw(0,0);    //draw background image

    Cannonimg.Draw(0,160);  //draw cannon 

    Homeimg.Draw(260,5); //generate home image
    
    Shopimg.Draw(260,30); //generate shop image
};

//class for the cannon
class Cannon
{
    public:
        Cannon();   
        void movecannon();
        float cx, cy;
    private:
        float Cannon_speed;
};

//constructor for the cannon class
Cannon::Cannon()
{
    cx = 135.0;
    cy = 160;
    Cannon_speed = 6.0;
}

//function to move the cannon based on user input
void Cannon::movecannon()
{
    //tracks if user presses right or left arrows and moves the cannon accordingly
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

//class for the bullets
class bullet
{
    public:
        bullet();
        void shootbullet(float , float );
        void movebullet();
        float bx[10000], by[10000], power;
        int count, bulletnum, bulletfirecount, spreadlevel;
    private:
        float Bullet_speed, number;
};

//constructor for the bullet class
bullet::bullet()
{
    bulletnum = -1;
    count=0;
    Bullet_speed=4.0;
    power=1.0;
    number=1.0;
    bulletfirecount = 1;
    spreadlevel = 0;
};

//function to spawn bullets based on the cannon's position and the spread level
//spread level determines how many bullets are spawned at a time
void bullet::shootbullet(float Cannon_y, float Cannon_x)
{
        if (bulletnum >= 9997)
        {
            return;
        }
        if (spreadlevel == 0)
        {
            bulletnum+=1;
            bx[bulletnum] = Cannon_x+21;
            by[bulletnum] = Cannon_y-5;

            count +=1;
        }
        else
        if (spreadlevel == 1)
        {
           bulletnum+=1;
            bx[bulletnum] = Cannon_x+19;
            by[bulletnum] = Cannon_y-5;

            bulletnum+=1;
            bx[bulletnum] = Cannon_x+23;
            by[bulletnum] = Cannon_y-5;

            count +=2;
        }
        else if (spreadlevel == 2)
        {
            bulletnum+=1;
            bx[bulletnum] = Cannon_x+16;
            by[bulletnum] = Cannon_y-5;

            bulletnum+=1;
            bx[bulletnum] = Cannon_x+21;
            by[bulletnum] = Cannon_y-5;

            bulletnum+=1;
            bx[bulletnum] = Cannon_x+26;
            by[bulletnum] = Cannon_y-5;

            count +=3;
        }
        else if (spreadlevel == 3)
        {

           bulletnum+=1;
            bx[bulletnum] = Cannon_x+14;
            by[bulletnum] = Cannon_y-5;

            bulletnum+=1;
            bx[bulletnum] = Cannon_x+19;
            by[bulletnum] = Cannon_y-5;

          
            bulletnum+=1;
            bx[bulletnum] = Cannon_x+23;
            by[bulletnum] = Cannon_y-5;

            bulletnum+=1;
            bx[bulletnum] = Cannon_x+27;
            by[bulletnum] = Cannon_y-5;

            count +=4;
        }
        else if (spreadlevel == 4)
        {
             bulletnum+=1;
            bx[bulletnum] = Cannon_x+11;
            by[bulletnum] = Cannon_y-5;

            bulletnum+=1;
            bx[bulletnum] = Cannon_x+16;
            by[bulletnum] = Cannon_y-5;

            bulletnum+=1;
            bx[bulletnum] = Cannon_x+21;
            by[bulletnum] = Cannon_y-5;

            bulletnum+=1;
            bx[bulletnum] = Cannon_x+26;
            by[bulletnum] = Cannon_y-5;

            bulletnum+=1;
            bx[bulletnum] = Cannon_x+31;
            by[bulletnum] = Cannon_y-5;

            count +=5;
        }
        
    
}

//function to move each bullet up the screen and draw them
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

//class for the coins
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

//constructor for the coin class
Coin::Coin()
{
    count = 0;
}

//function to spawn a coin at a specific location (where the block was destroyed)
void Coin::makecoin(float x, float y)
{
    coinx[count] = x;
    coiny[count] = y;
    active[count] = 1;
    count ++;
}

//function to update the coins location and draw them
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

//function to check if the cannon is close enough to collect a coin and if so, adds to the player's coin count
void Coin::collect(float cannonx, float cannony, int *coins)
{
    for (int i = 0; i<count; i++) //checks if the cannon is close enough to collect the coin for every coin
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

//class for the blocks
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

//constructor for the block class
Block::Block()
{
    blknumber=-1;
    count = 0;
    xspeed=1.0;
    blkaccel = .1;
    idx = 0;
    blockstrength = 1;
};

//function to spawn a block at a random location at the top of the screen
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

//function to move the blocks down the screen and draw them
void Block::moveblock()
{
    for (int i = 0; i<count; i++)
    {
        idx = blknumber - i;
        if (blkhealth[idx] > 0)
        {
            blkspeedy[idx] += blkaccel;
            //cap foir block speed
            if(blkspeedy[idx] > 6)
            {
                blkspeedy[idx] = 6;
             }   
            blkx[idx] += blkspeedx[idx];
            blky[idx] += blkspeedy[idx];

            if (blksize[idx] == 0)//small block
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

//function to check if a bullet has hit a block / reduces the block's health and spawns coins if the block is destroyed
void Block::hurtblock(int power, int bulletcount, float bx[], float by[], int *Score)
{
    for (int i=0; i<count; i++)
    {
        idx = blknumber - i;

        if (blkhealth[idx]>0)
        {
            for (int j=0; j<bulletcount; j++)
            {
                if (blksize[idx] == 0)//small block
                {
                    if (bx[j]>=blkx[idx] && bx[j]<=blkx[idx]+30 && by[j]>=blky[idx] && by[j]<=blky[idx]+30)
                    {
                        blkhealth[idx] -= power;

                        by[j] = -50;
                        (*Score) += 1;

                        if(blkhealth[idx] <= 0)
                            {
                                blkhealth[idx] = -999;
                                MyCoins.makecoin(blkx[idx], blky[idx]);
                                break;
                            }
                    }
                }
                
                if (blksize[idx] == 1)//med block
                {
                    if (bx[j]>=blkx[idx] && bx[j]<=blkx[idx]+50 && by[j]>=blky[idx] && by[j]<=blky[idx]+50)
                    {
                        blkhealth[idx] -= power;

                        by[j] = -50;
                        (*Score) += 1;

                        if (blkhealth[idx] <= 0)
                        {
                            MyCoins.makecoin(blkx[idx], blky[idx]);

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

                            blkhealth[idx] = -999; //mark original block as dead

                            break; //breaks out of the for loop to avoid multiple splits from one bullet
                        }
                    }
                }
                
                if (blksize[idx] == 2)//large block
                {
                    if (bx[j]>=blkx[idx] && bx[j]<=blkx[idx]+75 && by[j]>=blky[idx] && by[j]<=blky[idx]+75)
                    {

                        blkhealth[idx] -= power;

                        by[j] = -50;
                        (*Score) += 1;
                                

                        if(blkhealth[idx] <= 0)
                            {
                                
                                MyCoins.makecoin(blkx[idx], blky[idx]);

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

                                blkhealth[idx] = -999; //set to a very low number to avoid multiple coins spawning

                                break;//breaks out of the for loop to avoid multiple splits from one bullet
                        }
                    }
                }              
            }
        }
    }
}

//function to check if the blocks have hit the ground or the sides of the screen and bounce in the opposite direction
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

//function to check if the cannon has been hit by a block and to return 1 if it has been hit and 0 if it has not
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

//class for the game stats
class GameStats
{
    public:
        GameStats();
        void ingamestats();
        int Level, Score, Coins;
        int HighScore, MaxCoins;
        int Highlevel;
    
};

//constructor for the game stats class
GameStats::GameStats()
{
    Level = 1;
    Score = 0;
    Coins = 0;
    HighScore = 0;
    MaxCoins = 0;
    Highlevel = 1;
}

//function to draw the in-game stats on the screen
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

//function to check if the user has pressed the home button and return 1 if they have and 0 if they have not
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

//function to draw the stats screen if user presses stats in start screen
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

    LCD.WriteAt("High level: ", 20, 110);
    LCD.WriteAt(Stats.Highlevel, 180, 110);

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

//function to draw the instructions screen if user presses instructions in start screen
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

//function to draw the credits screen if user presses credits in start screen
void showcredits()
{
    float x, y;
    int page = 1;

    while(1)
    {
        LCD.Clear();

        if(page == 1)
        {
            LCD.SetFontColor(SCARLET);
            LCD.WriteAt("Credits",130,10);

            LCD.SetFontColor(WHITE);
            LCD.WriteAt("Developers:",15,50);
            LCD.WriteAt("Stewart Christophel",25,75);
            LCD.WriteAt("Jackson Sherrard",25,95);

            LCD.WriteAt("Graphics:",15,135);
            LCD.WriteAt("Created with Gemini",25,160);

            LCD.DrawRectangle(10,200,60,25);
            LCD.WriteAt("Back",18,205);

            LCD.DrawRectangle(240,200,60,25);
            LCD.WriteAt("Next",248,205);
        }
        else
        {
            LCD.SetFontColor(SCARLET);
            LCD.WriteAt("Assets",135,10);

            LCD.SetFontColor(WHITE);
            LCD.WriteAt("Action! - 3xBlast",25,60);
            LCD.WriteAt("The Fallen",25,85);
            LCD.WriteAt("- Jonathan Shaw",40,105);
            LCD.WriteAt("Arcade Detective",25,130);
            LCD.WriteAt("- Eric Matyas",40,150);
            LCD.WriteAt("Menu Click - NenadSimic",25,175);

            LCD.DrawRectangle(10,200,60,25);
            LCD.WriteAt("Prev",18,205);

            LCD.DrawRectangle(250,200,60,25);
            LCD.WriteAt("Done",258,205);
        }

        LCD.Update();

        while(LCD.Touch(&x,&y));

        while(!LCD.Touch(&x,&y));

        if(page == 1)
        {
            if(x >= 10 && x <= 70 && y >= 200 && y <= 225)
            {
                while(LCD.Touch(&x,&y));
                return;
            }

            if(x >= 240 && x <= 300 && y >= 200 && y <= 225)
            {
                page = 2;
                while(LCD.Touch(&x,&y));
            }
        }
        else
        {
            if(x >= 10 && x <= 70 && y >= 200 && y <= 225)
            {
                page = 1;
                while(LCD.Touch(&x,&y));
            }

            if(x >= 250 && x <= 310 && y >= 200 && y <= 225)
            {
                while(LCD.Touch(&x,&y));
                return;
            }
        }
    }
}

//function to draw the shop screen and handle purchases
int shop(GameStats *Stats, bullet *b1, float *fire_rate, int *damageCost, int *fireRateCost, int *spreadCost)
{
    float x, y;
    while(LCD.Touch(&x,&y));  // wait for release

    LCD.SetBackgroundColor(BLACK);
    LCD.Clear();
    LCD.SetFontColor(SCARLET);
    LCD.WriteAt("Shop", 130, 10);

    LCD.WriteAt("Coins: ", 20, 40);
    LCD.WriteAt(Stats->Coins, 100, 40);

    //shop items
    LCD.SetFontColor(WHITE);
    //damage upgrade
    LCD.DrawRectangle(20,80,174,24);
    LCD.WriteAt("+1 Damage (",22,82);
    LCD.WriteAt(*damageCost, 155, 82);
    LCD.WriteAt(")", 180, 82);

    //fire rate upgrade
    LCD.DrawRectangle(20,130,208,24);

    if (*fire_rate <= MIN_FIRE_RATE)
    {
        LCD.SetFontColor(GRAY);
        LCD.WriteAt("MAX FIRE RATE",22,132);
        
    }
    else
    {
        LCD.SetFontColor(WHITE);
        LCD.WriteAt("+1 Fire Rate (",22,132);
        LCD.WriteAt(*fireRateCost, 190, 132);
        LCD.WriteAt(")", 215, 132);
    }

    //spread shot
    LCD.DrawRectangle(20,180,220,24);
  
    if (b1->spreadlevel == 0)
    {
        LCD.SetFontColor(WHITE);
        LCD.WriteAt("2 Shot Spread (25)",22,182);
    }
    else
    if (b1->spreadlevel == 1)
    {
        LCD.SetFontColor(WHITE);
        LCD.WriteAt("3 Shot Spread (35)",22,182);

    }
    else if (b1->spreadlevel == 2)
    {
        LCD.SetFontColor(WHITE);
        LCD.WriteAt("4 Shot Spread (45)",22,182);
        
    }
    else if (b1->spreadlevel == 3)
    {
        LCD.SetFontColor(WHITE);
        LCD.WriteAt("5 Shot Spread (55)",22,182);
        
    }
    else if (b1->spreadlevel == 4)
    {
        LCD.SetFontColor(GRAY);
        LCD.DrawRectangle(20,180,220,24);
        LCD.WriteAt("MAX SPREAD SHOT",22,182);
        
    }
   
    //back button
    LCD.DrawRectangle(230, 20, 54, 24);
    LCD.WriteAt("Back", 233, 25);

    LCD.Update();

    while(1)
    {
        if(LCD.Touch(&x,&y))
        {
            //buy +1 damage
            if (x>=20 && x<=200 && y>=80 && y<=105)
            {
                if (Stats->Coins >= *damageCost)
                {
                    Stats->Coins -= *damageCost; //decrease coins by cost
                    b1->power += 1;
                    
                    *damageCost += 5;//increase cost for next purchase
                    
                    shop(Stats, b1, fire_rate, damageCost, fireRateCost, spreadCost);//redraw shop to update coins and power

                   return 1;
                }
            }

            //buy +1 firerate
            if (x>=20 && x<=220 && y>=130 && y<=155)
            {
                if (Stats->Coins >= *fireRateCost && *fire_rate > MIN_FIRE_RATE)
                {
                    Stats->Coins -= *fireRateCost; //decrease coins by cost
                    *fire_rate /= 1.5;
                    
                    if (*fire_rate < MIN_FIRE_RATE)
                    {
                        *fire_rate = MIN_FIRE_RATE; // Ensure fire rate does not go below minimum
                    }
                    *fireRateCost += 5;//increase cost for next purchase

                     shop(Stats, b1, fire_rate, damageCost, fireRateCost, spreadCost);//redraw shop to update coins and power
                      return 1;
                }
            }

            //buy spread shot
            if (x>=20 && x<=240 && y>=180 && y<=205)
            {
                if (Stats->Coins >= *spreadCost)
                {
                    if (b1->spreadlevel < 4)
                    {
                       Stats->Coins -= *spreadCost;

            b1->spreadlevel++;

            *spreadCost += 10;

            shop(Stats, b1, fire_rate, damageCost, fireRateCost, spreadCost);
                    }
                    
                   return 1;
                }
            }
            //back button
            if (x>=230 && x<=284 && y>=20 && y<=44)
            {
                Click.play();
                Sleep(200);

                while(LCD.Touch(&x,&y));
                return 0;
            }
        }
        
    }
}

//function to check if the user has pressed the shop button and return 1 if they have and 0 if they have not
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

//main function to run the game
int main()
{
    //initializes the cannon, bullet, block, and game stats objects
    Cannon MyCannon;
    bullet b1;
    Block blk;
    GameStats Stats;
    //opens all the images used in the game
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

    //sets volume for all the music used in the game
    home_music.setVolume(0.2);
    game_music.setVolume(0.15);
    Dead_music.setVolume(0.5);
    Click.setVolume(1.00);

    //initializes variables for the game
    float fire_rate=1, n = fire_rate, x, y, spawn_timer = 0.0, spawn_rate = 2.0;
    int damageCost = 10, fireRateCost = 10;
    int home = 0, bulletcountcounter = 0, lastscore = 0;
    int levelUpFrames = 0, spreadCost = 25, gotoMenu = 0;

        //presents the start screen and plays the home music
        startscreen();
        home_music.play();
        
        while(1)
        {
            //waits for user to click and checks if click was one of the buttons
            if(LCD.Touch(&x,&y))
            {
                //start game if user clicks the play button
                if (x>=110 && x<=210 && y>=110 && y<=135)
                {
                    //stops home music and plays game music
                    Click.play();
                    Sleep(200);
                    home_music.pause();
                    game_music.setVolume(0.05);
                    game_music.restart();
                    game_music.play();
                    Sleep(100);
                    game_music.setVolume(0.1);
                    Sleep(100);
                    game_music.setVolume(0.15);
                  
                    //resets the cannon, bullet, block, and game stats objects
                    startgame();

                    while(1)
                    {
                        //draws the background, home button, and shop button
                        Backgroundimg.Draw(0,0);
                        Homeimg.Draw(260,5);
                        Shopimg.Draw(260,30);

                        //these lines make the LEVEL UP flicker if user levels up
                        if(levelUpFrames > 0)
                        {
                            //every other pass through the while loop
                            if (levelUpFrames%2 == 0)
                            {
                                LCD.SetFontColor(SCARLET);
                                LCD.WriteAt("LEVEL UP!", 110, 100);
                            }
                            levelUpFrames--;
                        }

                        //moves the cannon and draws it
                        MyCannon.movecannon();

                        //moves the bullets and draws them
                        b1.movebullet();

                        //checks if enough time has passed to shoot a bullet and if so, shoots a bullet
                        if (n >= fire_rate)
                        {
                            b1.shootbullet(MyCannon.cy, MyCannon.cx);
                            n=0;
                        }

                        //checks if enough time has passed to spawn a block and if so, spawns a block
                        if (spawn_timer >= spawn_rate)
                        {
                            blk.makeblock();
                            spawn_timer = 0;
                        }

                        //moves the blocks and draws them
                        blk.moveblock();

                        //checks if a bullet has hit a block and the block's health and spawns coins if the block is destroyed   
                        blk.hurtblock(b1.power, b1.count, b1.bx, b1.by, &Stats.Score);

                        //moves the coins and draws them
                        MyCoins.movecoin();

                        //checks if a block has hit the ground or the sides of the screen and bounces it in the opposite direction
                        blk.blockbounce();

                        //draws the in-game stats on the screen
                        Stats.ingamestats();

                        //checks if the cannon has been hit by a block and pauses the game music, plays the dead music, and presents the game over menu
                        int die = blk.cannon_die(MyCannon.cy, MyCannon.cx, b1.count);

                        if (die == 1)
                        {
                            game_music.pause();
                            Dead_music.play();
                            
                            //checks for max score
                            if (Stats.Score > Stats.HighScore)
                            {
                                Stats.HighScore = Stats.Score;
                            }
                            
                        
                            //game over menue until user chooses to go back to the main menu, try again, or go to the shop
                            while(1){
                            

                            int option = gameovermenu();
                            if (option == 0)
                            {
                                Click.play();
                                Sleep(200);
                                home_music.play();
                                Dead_music.pause();

                                gotoMenu = 1;
                                break;
                            }
                            
                            else if (option == 1) //try again
                            {
                                gotoMenu = 0;

                                Click.play();
                                Sleep(200);
                                Dead_music.pause();
                                home_music.pause();
                                game_music.restart();
                                game_music.play();
                                

                                 //saves data before resuming
                                int lastblkstrength = blk.blockstrength;
                                float lastpower = b1.power;
                                int lastspread = b1.spreadlevel;
                                
                                
                                //recreate bullets, blocks, and cannon
                                MyCannon = Cannon();
                                b1 = bullet();
                                MyCoins = Coin();
                                blk = Block();

                                //reset stats
                                blk.blockstrength = lastblkstrength;
                                b1.power = lastpower;
                                b1.spreadlevel = lastspread;

                                startgame();
                                Stats.Score = 0;
                                lastscore = 0;
                                bulletcountcounter = 0;
                                b1.bulletfirecount = 1;
                                break;

                            }
                            
                            
                            else if (option == 2) //coppletely restart game
                            {
                                    gotoMenu = 0;

                                Click.play();
                                Sleep(200);
                                home_music.pause();
                                Dead_music.pause();
                                game_music.restart();
                                game_music.play();


                                MyCannon = Cannon();
                                b1 = bullet();
                                MyCoins = Coin();
                                blk = Block();

                                //reset stats
                                Stats.Score = 0;
                                Stats.Level = 1;
                                Stats.Coins = 0;    

                                //reset shop upgrades
                                b1.power = 1;
                                fire_rate = 1;
                                n = fire_rate;
                                b1.spreadlevel = 0;

                                //reset difficulty
                                spawn_rate = 2.0;
                                blk.blockstrength = 1;
                                bulletcountcounter = 0;
                                levelUpFrames = 0;
                                lastscore = 0;
                                spawn_timer = 0.0;

                                //reset shop prices
                                damageCost = 10;
                                fireRateCost = 10;
                                spreadCost = 25;
                                b1.bulletfirecount = 1;

                                startgame();
                                break;
                            }
                            else if (option == 3) //go to shop
                            {
                                Dead_music.pause();
                                Click.play();
                                Sleep(200);
                                int shopResult =shop(&Stats, &b1, &fire_rate, &damageCost, &fireRateCost, &spreadCost);


                                if(shopResult == 0) //if back button pressed, go back to game over menu
                                {
                                    Dead_music.restart();
                                    Dead_music.play();
                                    continue;
                                }
                               
                            }
                          
                        }

                        if(gotoMenu == 1)
                            {
                                startscreen();
                                break;
                            }
                    }

                                                
                    //checks if the cannon is close enough to collect a coin and adds to the player's coin count
                    MyCoins.collect(MyCannon.cx, MyCannon.cy, &Stats.Coins);

                    //checks for max coins after collecing coins
                    if(Stats.Coins > Stats.MaxCoins)
                    {
                        Stats.MaxCoins = Stats.Coins;
                    }

                    //checks if the user has pressed the home button and goes back to the start screen
                    home = gohomemidgame();

                    //checks if the user has pressed the shop button and goes to the shop
                    if(openshop())
                    {
                        shop(&Stats, &b1, &fire_rate, &damageCost, &fireRateCost, &spreadCost);

                        startgame();

                         while(LCD.Touch(&x,&y));
                    }
                        
                    //checks if the player has leveled up and increases the level, spawn rate, block strength, and bullet count
                    if (Stats.Score-lastscore >= 25 * pow(1.5, Stats.Level - 1))
                    {
                        Stats.Level += 1;
                        if(Stats.Level > Stats.Highlevel)
                        {
                            Stats.Highlevel = Stats.Level;
                        }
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

                        //increments the timers for shooting bullets and spawning blocks
                        n += .1;
                        spawn_timer +=  .02;

                        //if home is pressed then pause the game music, play the click sound, and go back to the start screen
                        if (home == 1)
                        {
                            Click.play();
                            Sleep(200);
                            game_music.pause();
                            home_music.play();

                            startscreen();
                            break;
                        }
                        
                        
                        
                    }
                }
                
                //if user clicks the stats button, show the stats screen
                else if (x>=110 && x<=210 && y>=140 && y<=165)
                {
                    Click.play();
                    Sleep(200);

                    showstats(Stats);
                    startscreen();
                }

                //if user clicks the instructions button, show the instructions screen
                else if (x>=110 && x<=210 && y>=170 && y<=195)
                {
                    Click.play();
                    Sleep(200);

                    showinstructions();
                    startscreen();
                }

                //if user clicks the credits button, show the credits screen
                else if (x>=110 && x<=210 && y>=200 && y<=225)
                {
                    Click.play();
                    Sleep(200);

                    showcredits();
                    startscreen();
                }

                //if user clicks quit it quits game
                else if (x >= 10 && x <= 72 && y >= 210 && y <= 230) //quit button
                {
                    Click.play();
                    Sleep(200);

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
/* Refrences:
3xBlast. Action! background music. OpenGameArt. https://opengameart.org/users/3xblast
Canva used to create the user manual, flyer, and edit some graphics. https://www.canva.com
FEH SDP Simulator Documentation. Ohio State University. https://u.osu.edu/sdpsimulator/
Google Gemini used to generate some graphics. https://gemini.google.com
Matyas, Eric. The Arcade Detective. Background music. https://opengameart.org/users/eric-matyas
"Michigan Wolverines Logo". https://en.wikipedia.org/wiki/File:Michigan_Wolverines_logo.svg
Microsoft Visual Studio Code. https://code.visualstudio.com/
Movavi Video Editor to make the consumer elevator pitch. https://www.movavi.com/video-editor-plus/
"New Switch Joy-Con replacements will give you that extra wide
grip." https://www.polygon.com/2019/6/13/18677610/nintendo-switch-joyconreplacements-hori-grip-controller/
Shaw, Jonathan. The Fallen (RPG Orchestral Essentials). OpenGameArt https://opengameart.org/users/InspectorJ */
