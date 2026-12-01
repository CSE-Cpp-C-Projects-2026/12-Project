#include<iostream>
#include<vector>
#include<string>
#include<fstream>
using namespace std;
class area_details
{
    public:
    int area_id;
    double roof_area,roof_len,roof_wid;
    string roof_type,user_location;
    void get_areadet()
    {
        
        cout<<"=========Collection Area Registratiion============"<<endl;
        cout<<"Enter the length of your buliding roof(in m): ";
        cin>>roof_len;
        cout<<"\nEnter the width of the roof top(in m): ";
        cin>>roof_wid;
        cout<<"\nEnter thr roof type whether Concrete or Tile: ";
        cin>>roof_type;
        cout<<"\nEnter your location: ";
        cin>>user_location;
        roof_area=roof_len*roof_wid;
        insert_area_det();
    }
    void insert_area_det()
    {
        int id=get_next_id();
        ofstream file("user_area_det.txt",ios::app);
        file<<endl<<id<<" "<<roof_len<<" "<<roof_wid<<" "<<roof_area<<" "<<user_location;
        file.close();
        cout<<"Registration successful!"<<endl;
        cout<<"Your Area ID is: "<<id<<endl;
        
    }
    int get_next_id()
    {
        ifstream file("user_area_det.txt");
        int id=100;
        double len,wid,area;
        while(file>>id>>len>>wid>>area)
        {
            if(id>area_id)
            {
                area_id=id;
            }
        }
        file.close();
        area_id++;
        return area_id;
    }
    void search_area()
    {
        ifstream file("user_area_det.txt");
        int search_id,id;
        double len,wid,area;
        bool found=false;
        cout<<"\nEnter the area ID to be searched: ";
        cin>>search_id;
        while(file>>id>>len>>wid>>area)
        {
            if(search_id==id)
            {
                cout<<"\nRECORD FOUND!"<<endl;
                cout<<"Area ID: "<<id<<endl;
                cout<<"Roof-top length: "<<len<<endl;
                cout<<"Roof-top width: "<<wid<<endl;
                cout<<"Roof-top area: "<<area<<endl;
                found=true;
                break;
            }
            
        }
        file.close();
        if(found==false)
        {
            cout<<"RECORD NOT FOUND!!"<<endl;
        }
    }
    
};

class tank_details:protected area_details
{
    int tank_id;
    double tank_cap;
    public:
    void get_tank()
    {
        cout<<"------Storage Tank Details--------"<<endl;
        cout<<"Enter your AREA ID: "<<endl;
        cin>>tank_id;
        cout<<"Enter the total tank capacity(in litres): ";
        cin>>tank_cap;

    }
};

int main()
{
    
    int option;
    do{
        area_details area_obj;
        tank_details tank;
        cout<<"\n==========RAINWATER HARVESTING MANAGEMENT============"<<endl;
        cout<<"1.Collection Area Info"<<endl<<"2.Rainfall Records"<<endl<<"3.Rainwater Usage Info"<<endl<<"4.Storage Tank Details"<<endl<<"5.Maintanence Amount"<<endl<<"6.Overall Performance Report"<<endl<<"7.Exit"<<endl;
        cin>>option;
        if(option<=0 ||option>7)
        {
            cout<<"INVALID OPTION!!"<<endl;
        }
        else if(option==7)
        {
            cout<<"THANK YOU!!"<<endl;
        }
        else{
            switch(option)
            {
                case 1:
                int reg_op;
                cout<<"Enter the action: "<<endl<<"1.User registration\n2.Search area by ID\n3.Display area details\n4.Upadate records";
                cin>>reg_op;
                if(reg_op==1)
                {
                    area_obj.get_areadet();
                }
                else if(reg_op==2)
                {
                   area_obj.search_area();
                }
                
                break;
                case 4:
                tank.get_tank();
                break;
            }
        }
    }while(option>=1 && option<7);
    return  0;
}
