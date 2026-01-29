#include<iostream>
#include<raylib.h>


int player_score = 0 ; 
int ai_score = 0 ; 

Color Green = Color{30, 180, 80,40}; 
Color Dark_Green = Color{20 , 160, 133, 255}; 
Color Light_Green = Color{130, 204, 184, 255}; 
Color Yellow = Color{243, 214, 90, 150}; 



class Ball{
    public: 
    float x , y ; 
    int speed_x , speed_y; 
    int radious ;

    void draw(){
        DrawCircle(x , y , radious, Yellow) ; 
    }

    void update(){
        x+=speed_x; 
        y+= speed_y; 

        if (y+radious>= GetScreenHeight()||y-radious<=0){
            speed_y*=-1; 
            
        }
        if (x+radious>= GetScreenWidth()){
            player_score++; 
            ResetBall();
            }
        
        
        
        if (x-radious<=0){
            ai_score++;  
            ResetBall(); 
            
        }
    }

    void ResetBall(){
        x = GetScreenWidth()/2; 
        y = GetScreenHeight()/2 ; 
        int speed_choices[2]= {1,-1}; 
        speed_x *= speed_choices[GetRandomValue(0,1)]; 
        speed_y *= speed_choices[GetRandomValue(0,1)]; 
    }
};

class Paddle {
    public: 
        float x,y; 
        float width , height ; 
        int speed ; 
    
        void draw(){ 
           
            DrawRectangleRounded(Rectangle{x,y,width,height}, 0.8,0,WHITE); 

        }

        void update(){
            if (IsKeyDown(KEY_UP)){
                y-= speed; 
            }
            if (IsKeyDown(KEY_DOWN)){
                y+=speed; 
            }
            if (y < 0){
                y = 0;
            } 
            if (y + height > GetScreenHeight()) 
            {
                 y = GetScreenHeight() - height;

            }
        }



};

class AI :public Paddle  {

public  :
    void update(int ball_y){

        if (y+height/2< ball_y){
            y+= speed; 
        }
        if (y+height/2 >= ball_y)    {
            y-= speed; 
        }
    }
};
 
Ball ball ; 
Paddle player ; 
AI ai; 
int main(){  
    const int WINDOW_HEIGNT = 600; 
    const int WINDOW_WIDTH = 1000; 
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGNT, "Pong Game") ; 
    SetTargetFPS(60); 
    
 // ball 
    ball.radious= 14 ; 
    ball.x = WINDOW_WIDTH/2; 
    ball.y = WINDOW_HEIGNT/2; 
    ball.speed_x = 5; 
    ball.speed_y = 5 ; 

// player 
    player.x= 10 ; 
    player.y = WINDOW_HEIGNT/2 ;
    player.width = 14; 
    player.height= 60 ; 
    player.speed = 7; 

// ai
    ai.width = 14; 
    ai.height= 60 ; 
    ai.x= WINDOW_WIDTH-ai.width-10 ; 
    ai.y = WINDOW_HEIGNT/2 -ai.height/2;
    ai.speed = 4; 
    
    while (!WindowShouldClose()) { 
        BeginDrawing();
        ClearBackground(Dark_Green);
        DrawRectangle(0,0, WINDOW_WIDTH/2,WINDOW_HEIGNT,Green);
        DrawCircle(WINDOW_WIDTH/2, WINDOW_HEIGNT/2, 120, Light_Green); 

        // Update objects
        ball.update();
        player.update();
        ai.update(ball.y);

        // Collision 
        if (CheckCollisionCircleRec(Vector2{ball.x , ball.y} , ball.radious, Rectangle{player.x , player.y , player.width, player.height})){
            ball.speed_x*= -1 ; 
            
        }

         if (CheckCollisionCircleRec(Vector2{ball.x , ball.y} , ball.radious, Rectangle{ai.x , ai.y , ai.width, ai.height})){
            ball.speed_x*= -1 ; 
        }
        

        // Draw objects
        ball.draw();
        player.draw();
        ai.draw(); 
        DrawText(TextFormat("%i",player_score), WINDOW_WIDTH/8-60, WINDOW_HEIGNT/6-80, 60, WHITE); 
        DrawText(TextFormat("%i",ai_score), WINDOW_WIDTH-115, WINDOW_HEIGNT/6-80, 60, WHITE); 
        DrawLine(WINDOW_WIDTH/2, 0 , WINDOW_WIDTH/2, WINDOW_HEIGNT, WHITE);

        EndDrawing(); 
    }

}