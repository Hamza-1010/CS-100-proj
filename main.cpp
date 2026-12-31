
#include<iostream> 
#include<fstream>
#include<iomanip>
#include<Windows.h>//for sleep function
#include<stdlib.h>//for clear screen function
#include"map.cpp"//linking map file 
#include"function_map.cpp"//linking map function file 
#include<string>
#include<ctime>
#include<cctype>
#include"pixel_map.cpp"

using namespace std;

const int N = 26;
string result = "";

//same order as the cost matrix
string names[N]={"SSE","SDSB","Sports Complex","MGSHSS","Law School","Library","REDC","PDC","Masjid","Aquatic Centre","Khokha","M1 Hostel","M2 Hostel","M3 Hostel","M4 Hostel","M5 Hostel","M6 Hostel","M7 Hostel","F1 Hostel","F2 Hostel","F3 Hostel","F4 Hostel","F5 Hostel","F6 Hostel","Cricket Ground","Tennis Courts"};

//adjacency/cost matrix to store distance in metres between each node, 0 means not connected
int adj[N][N] = {
//    SSE SDSB  Spt  HSS  Law  Lib REDC  PDC  Msj  Aqu  Khk   M1   M2   M3   M4   M5   M6   M7   F1   F2   F3   F4   F5   F6  Crk  Ten
    {   0,   0,   0,   0,   0,   0,   0, 100,   0,   0,   0,   0,   0,   0,   0, 121, 123,   0,   0,   0,   0,   0,   0,   0,   0,   0}, // SSE
    {   0,   0, 127,   0,   0,   0,   0,   0,  93, 141,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0}, // SDSB
    {   0, 127,   0,   0,   0,   0,  95,   0, 127,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,  47}, // Sports Complex
    {   0,   0,   0,   0, 112,  75,  90,  93, 132,   0, 102,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0}, // MGSHSS
    {   0,   0,   0, 112,   0, 119,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 142,   0,   0,   0}, // Law School
    {   0,   0,   0,  75, 119,   0,   0,   0, 118,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,  64,   0,   0,   0,   0,   0}, // Library
    {   0,   0,  95,  90,   0,   0,   0,   0,  89,   0,   0,   0,   0,   0,   0,   0, 171,   0,   0,   0,   0,   0,   0,   0,   0,   0}, // REDC
    { 100,   0,   0,  93,   0,   0,   0,   0,   0,   0,  43,   0,   0,   0,   0, 137,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0}, // PDC
    {   0,  93, 127, 132,   0, 118,  89,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 145,   0,   0,   0,   0,   0,   0}, // Masjid
    {   0, 141,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,  99,  72}, // Aquatic Centre
    {   0,   0,   0, 102,   0,   0,   0,  43,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0}, // Khokha
    {   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,  71,   0,  65,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0}, // M1 Hostel
    {   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,  71,   0,  68,  95,   0,   0,  72,   0,   0,   0,   0,   0,   0, 168,   0}, // M2 Hostel
    {   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,  68,   0,  71,  60,  71,  63,   0,   0,   0,   0,   0,   0,   0,   0}, // M3 Hostel
    {   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,  65,  95,  71,   0,   0,  63,   0,   0,   0,   0,   0,   0,   0,   0,   0}, // M4 Hostel
    { 121,   0,   0,   0,   0,   0,   0, 137,   0,   0,   0,   0,   0,  60,   0,   0,  42,   0,   0,   0,   0,   0,   0,   0,   0,   0}, // M5 Hostel
    { 123,   0,   0,   0,   0,   0, 171,   0,   0,   0,   0,   0,   0,  71,  63,  42,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0}, // M6 Hostel
    {   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,  72,  63,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,  47}, // M7 Hostel
    {   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,  43,  84,  85, 101,   0,   0}, // F1 Hostel
    {   0,   0,   0,   0,   0,   0,   0,   0, 145,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,  49,   0,   0, 119,   0,   0}, // F2 Hostel
    {   0,   0,   0,   0,   0,  64,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,  43,  49,   0,   0,   0,   0,   0,   0}, // F3 Hostel
    {   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,  84,   0,   0,   0,  49,  96,   0,   0}, // F4 Hostel
    {   0,   0,   0,   0, 142,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,  85,   0,   0,  49,   0,   0,   0,   0}, // F5 Hostel
    {   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 101, 119,   0,  96,   0,   0,   0,   0}, // F6 Hostel
    {   0,   0,   0,   0,   0,   0,   0,   0,   0,  99,   0,   0, 168,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0}, // Cricket Ground
    {   0,   0,  47,   0,   0,   0,   0,   0,   0,  72,   0,   0,   0,   0,   0,   0,   0,  47,   0,   0,   0,   0,   0,   0,   0,   0} // Tennis Courts
};

void AI_animate_1(string str){ // creates a dynamic animation of word
    for(size_t x=0;x<str.length();x++){
        Sleep(15);
        cout<<str[x];
    }   
}
void AI_animate_2(string str1){ //creates sliding animation of word
    for(int x =0 ;x<52;x++){
        for(int i=0;i<x;i++){
            cout<<" ";
        }
        cout<<str1;
        Sleep(5);
        system("cls");
    }
    cout<<"******____________________________________________________"<<str1<<"______________________________________________________*******";

}


int minimum_distance(int distance[], bool visited[]) // finding nearest unvisited node
{    
    const int INF = 1000;
    int minimum=INF;
    int index=-1;
              
    for(int k=0;k<N;k++) 
    {
        if(visited[k]==false && distance[k]<minimum)      
        {
            minimum=distance[k];
            index=k;
        }
    }
    return index;
}


void show_place(string place){//outputing picture of each location to show result and then writing to global variable result
    string picture="";
    if(place=="SSE"){
        SSE();
        picture=SSE1();
    }
    else if(place=="SDSB"){
        SDSB();
        picture=SDSB1();
    }
    else if(place=="Sports Complex"){
        sports_complex();
        picture=sports_complex1();
    }
    else if(place=="MGSHSS"){
        HSS();
        picture=HSS1();
    }
    else if(place=="Law School"){
        SAHSOL();
        picture=SAHSOL1();
    }
    else if(place=="Library"){
        library();
        picture=library1();
    }
    else if(place=="REDC"){
        REDC();
        picture=REDC1();
    }
    else if(place=="PDC"){
        PDC();
        picture=PDC1();
    }
    else if(place=="Masjid"){
        mosque();
        picture=mosque1();
    }
    else if(place=="Aquatic Centre"){
        aquatic_center();
        picture=aquatic_center1();
    }
    else if(place=="Khokha"){
        khokha();
        picture=khokha1();
    }
    else if(place=="M1 Hostel"){
        M1();
        picture=M11();
    }
    else if(place=="M2 Hostel"){
        M2();
        picture=M21();
    }
    else if(place=="M3 Hostel"){
        M3();
        picture=M31();
    }
    else if(place=="M4 Hostel"){
        M4();
        picture=M41();
    }
    else if(place=="M5 Hostel"){
        M5();
        picture=M51();
    }
    else if(place=="M6 Hostel"){
        M6();
        picture=M61();
    }
    else if(place=="M7 Hostel"){
        M7();
        picture=M71();
    }
    else if(place=="F1 Hostel"){
        F1();
        picture=F11();
    }
    else if(place=="F2 Hostel"){
        F2();
        picture=F21();
    }
    else if(place=="F3 Hostel"){
        F3();
        picture=F31();
    }
    else if(place=="F4 Hostel"){
        F4();
        picture=F41();
    }
    else if(place=="F5 Hostel"){
        F5();
        picture=F51();
    }
    else if(place=="F6 Hostel"){
        F6();
        picture=F61();
    }
    else if(place=="Cricket Ground"){
        cricket_ground();
        picture=cricket_ground1();
    }
    else if(place=="Tennis Courts"){
        tennis_court();
        picture=tennis_court1();
    }
    if(picture!="" && picture[picture.length()-1]!='\n'){
        picture=picture+"\n";
    }
    result=result+picture;
}


bool read_line(string &line){//reads input and removes extra spaces
    if(!getline(cin,line)){
        return false;
    }
    while(line!="" && isspace((unsigned char)line[0])){
        line.erase(0,1);
    }
    while(line!="" && isspace((unsigned char)line[line.length()-1])){
        line.erase(line.length()-1,1);
    }
    return true;
}


string lower_case(string str){
    for(size_t x=0;x<str.length();x++){
        str[x]=tolower((unsigned char)str[x]);
    }
    return str;
}


void wait_for_enter(string message){
    cout<<message;
    string line;
    read_line(line);
}


void check_window(){//checks if the window is big enough to show the map
    const int ROWS_NEEDED = 30;
    while(true){
        CONSOLE_SCREEN_BUFFER_INFO info;
        if(!GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE),&info)){
            return;
        }
        int columns=info.srWindow.Right-info.srWindow.Left+1;
        int rows=info.srWindow.Bottom-info.srWindow.Top+1;
        if(columns>=MAP_WIDTH && rows>=ROWS_NEEDED){
            return;
        }
        cout<<"This window is "<<columns<<" columns by "<<rows<<" rows. The map needs "<<MAP_WIDTH<<" columns by "<<ROWS_NEEDED<<" rows.\n";
        cout<<"Please maximise the window and press Enter, or type skip to continue anyway ";
        string answer;
        if(!read_line(answer) || lower_case(answer)=="skip"){
            return;
        }
    }
}


void dijkstras(int source,int ending){//finds shortest path between two nodes on the graph
    
    const int INF = 1000;
    const int INF_METRES = 1000000;
    int distance[N];//array containing minimum hops to each node
    int metres[N];//array containing distance in metres to each node
    int previous[N];//array containing previous node on the shortest path
    bool visited[N];
    for(int x=0;x<N;x++){ //initially all distances are infinity and all nodes are univisted
        distance[x]=INF; 
        metres[x]=INF_METRES;
        previous[x]=-1;
        visited[x]=false;
    }
    metres[source]=0;
    distance[source]=0; // source node as distance 0 as no cost from going to same node 
    
    for(int x = 0; x<N; x++)                           
    {
        int m=minimum_distance(distance,visited); // nearest unvisited node is index value m 
        if(m==-1){
            break;
        }
        visited[m]=true;

        for(int i = 0; i<N; i++){ //traversing graph and relaxing 
            if(adj[m][i]==0){
                continue;
            }
            int hops=distance[m]+1;
            int length_metres=metres[m]+adj[m][i];
            // if going through m takes less hops (or same hops but less metres), then update node
            if(hops<distance[i] || (hops==distance[i] && length_metres<metres[i])){
                distance[i]=hops;
                metres[i]=length_metres;
                previous[i]=m;
            }
        }
    }      

    cout<<"\n\n\n";
    if(distance[ending]==INF){
        cout<<"There is no route from "<<names[source]<<" to "<<names[ending]<<endl;
        result="There is no route from "+names[source]+" to "+names[ending]+"\n";
        return;
    }

    //going back from destination to source to get the path
    int path[N];
    int length=0;
    for(int node=ending;node!=-1;node=previous[node]){
        path[length]=node;
        length++;
    }
    string route=names[source];
    for(int a=length-2;a>=0;a--){
        route=route+" -> "+names[path[a]];
    }
    string steps="";
    for(int a=length-1;a>0;a--){
        steps=steps+names[path[a]]+" to "+names[path[a-1]]+": "+to_string(adj[path[a]][path[a-1]])+" metres\n";
    }

    AI_animate_1("The minimum number of hops required to traverse from ");
    cout<<names[source];
    AI_animate_1(" to ");
    cout<<names[ending];
    AI_animate_1(" is ");
    cout<<distance[ending]<<endl;
    AI_animate_1("The total distance you will travel is ");
    cout<<metres[ending]<<" metres"<<endl;
    AI_animate_1("You will need to traverse LUMS through following these directions :\n");
    cout<<route<<"\n\n";
    cout<<steps<<"\n";

    result="From "+names[source]+" to "+names[ending]+"\n";
    result=result+"Minimum number of hops: "+to_string(distance[ending])+"\n";
    result=result+"Total distance travelled: "+to_string(metres[ending])+" metres\n";
    result=result+"Route: "+route+"\n\n";
    result=result+steps+"\n";

    wait_for_enter("Press Enter to see your route on the map ");
    int in_order[N];
    for(int a=0;a<length;a++){
        in_order[a]=path[length-1-a];
    }
    cout<<"\n";
    generate_map(names,in_order,length);

    for(int a=1;a<length;a++){
        if(a==1){
            wait_for_enter("Press Enter to start walking ");
        }
        else{
            wait_for_enter("Press Enter for the next step ");
        }
        cout<<"\nStep "<<a<<" of "<<length-1<<": "<<names[in_order[a]]<<", "<<adj[in_order[a-1]][in_order[a]]<<" metres\n";
        show_place(names[in_order[a]]);
    }
    wait_for_enter("You have arrived at "+names[ending]+". Press Enter to finish ");
}


int find_location(string location){//finds index of location from its name or number
    for(int i=0;i<N;i++){
        if(lower_case(names[i])==lower_case(location) || to_string(i+1)==location){
            return i;
        }
    }
    return -1;
}


bool save(){//saves output of code in a text file with user specified name given user wants to store result and also states time of journey 
    time_t tm = time(0);
    string date_time = ctime(&tm);
    string name_of_file;
    while(true){
        cout<<"Enter the name of the file ";
        if(!read_line(name_of_file)){
            return false;
        }
        if(name_of_file==""){
            continue;
        }
        ofstream File(name_of_file+".txt");
        if(!File){
            cout<<"A file with that name could not be created, please try another name\n";
            continue;
        }
        File<<"The time at which you recorded the journey was "<<date_time;
        File<<result;
        File.close();
        if(!File){
            cout<<"The journey could not be written to the file\n";
            return false;
        }
        return true;
    }
}


int main (){
    check_window();
    AI_animate_2("LUMS Directions");
    cout<<endl<<endl;
    cout<<endl;
    AI_animate_1("Hey, if you are feeling a bit lost at LUMS, don't worry, this  program is here to help !\n");
    cout<<endl<<endl;
    AI_animate_1("All the significant places at LUMS are listed for you so you can input your location. \n\n\n");
    
    const int LIST_ROWS = (N+2)/3;
    for(int x=0;x<LIST_ROWS;x++){
        for(int i=x;i<N;i=i+LIST_ROWS){
            cout<<setw(4)<<i+1<<". ";
            AI_animate_1(names[i]);
            cout<<string(24-names[i].length(),' ');
        }
        cout<<"\n";
    }
    cout<<"\n\n";
    AI_animate_1("Map generation in progress....................\n ");
    cout<<endl;
    generate_map(names,NULL,0);
    AI_animate_1("You can type the number or the name of a place \n");

    int num_start=-1;
    int num_end=-1;
    while(true){
        string current_location;
        string final_location;
        AI_animate_1("Please enter your current location in LUMS \n");
        if(!read_line(current_location)){
            return 0;
        }
        AI_animate_1("Please enter the location you want to go to \n");
        if(!read_line(final_location)){
            return 0;
        }
        num_start=find_location(current_location);
        num_end=find_location(final_location);
        if(num_start==-1 || num_end==-1){
            AI_animate_1("It appears that the location that you have entered is not correct, please re-enter your locations\n");
        }
        else if(num_start==num_end){
            AI_animate_1("current location cannot be the same as final location\n");
        }
        else{
            break;
        }
    }
    
    dijkstras(num_start,num_end);
    cout<<endl;
    AI_animate_1("Do you want to store the result of this journey in a text file ? If yes enter yes, else enter no \n");
    cout<<endl;
    string decision;
    read_line(decision);
    if (lower_case(decision)=="yes" && save()){
        cout<<"Thanks for using the program !!!\n";
        cout<<"Your text file is saved in the folder you ran the program from  ";
    }
    else{
        cout<<"Thanks for using the program !!! ";
    }
    return 0;
}
