#include<iostream>
#include<string>
#include<Windows.h>//for coloured text
using namespace std;

const int MAP_WIDTH = 118;
const int MAP_HEIGHT = 21;
const int PLACES = 26;

//position of each box on the map, same order as names array
//                      SSE SDSB Spt HSS Law Lib REDC PDC Msj Aqu Khk  M1  M2  M3  M4  M5  M6  M7  F1   F2  F3  F4  F5   F6 Crk Ten
int map_x[PLACES]    = {  5, 100, 73,  46, 42, 73,  73, 20,100, 73, 26,  3, 18, 18,  3,  3, 18, 33, 88, 103, 88, 73, 58, 103, 48, 49};
int map_line[PLACES] = {  3,   1,  1,   3,  4,  3,   2,  3,  2,  0,  4,  0,  0,  1,  1,  2,  2,  1,  4,   3,  3,  4,  4,   4,  0,  1};

void set_colour(char colour, WORD normal){ //changes colour of text
    WORD background = normal & 0xF0;
    WORD text = normal;
    if(colour=='g'){
        text = background | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    }
    else if(colour=='y'){
        text = background | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    }
    else if(colour=='r'){
        text = background | FOREGROUND_RED | FOREGROUND_INTENSITY;
    }
    cout<<flush; //so old text keeps its colour
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE),text);
}

//creates pixel map of LUMS and highlights the route
void generate_map(string names[], int route[], int stops){
    string picture[MAP_HEIGHT];
    string colours[MAP_HEIGHT];
    for(int y=0;y<MAP_HEIGHT;y++){
        picture[y] = "|" + string(MAP_WIDTH-2,' ') + "|";
        colours[y] = string(MAP_WIDTH,'n');
    }
    picture[0] = "+" + string(MAP_WIDTH-2,'-') + "+";
    picture[MAP_HEIGHT-1] = picture[0];
    string title = " LUMS CAMPUS MAP (not to scale) ";
    picture[0].replace((MAP_WIDTH-title.length())/2,title.length(),title);

    for(int i=0;i<PLACES;i++){
        string name = names[i];
        while(name.length()<6){
            name = name + " ";
        }
        string label = "";
        char colour = 'n';
        for(int s=0;s<stops;s++){
            if(route[s]!=i){
                continue;
            }
            if(s==0){
                label = "[START]";
                colour = 'g';
            }
            else if(s==stops-1){
                label = "[END]";
                colour = 'r';
            }
            else{
                label = "[STEP "+to_string(s)+"]";
                colour = 'y';
            }
        }
        int width = name.length()+4;
        int x = map_x[i];
        int y = 1+map_line[i]*4;
        string number = "["+to_string(i+1)+"]";
        picture[y].replace(x,width,"+"+number+string(width-2-number.length(),'-')+"+");
        picture[y+1].replace(x,width,"| "+name+" |");
        picture[y+2].replace(x,width,"+"+label+string(width-2-label.length(),'-')+"+");
        for(int k=0;k<3;k++){
            colours[y+k].replace(x,width,string(width,colour));
        }
    }

    WORD normal = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
    CONSOLE_SCREEN_BUFFER_INFO info;
    if(GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE),&info)){
        normal = info.wAttributes;
    }
    for(int y=0;y<MAP_HEIGHT;y++){
        char current = 'n';
        for(int x=0;x<MAP_WIDTH;x++){
            if(colours[y][x]!=current){
                current = colours[y][x];
                set_colour(current,normal);
            }
            cout<<picture[y][x];
        }
        if(current!='n'){
            set_colour('n',normal);
        }
        cout<<"\n";
    }
    if(stops>0){
        set_colour('g',normal);
        cout<<"  START";
        set_colour('y',normal);
        cout<<"   STEPS ON THE WAY";
        set_colour('r',normal);
        cout<<"   END";
        set_colour('n',normal);
        cout<<"\n";
    }
}
