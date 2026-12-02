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
    void area_reg_menu()
    {
        int reg_op;
        cout<<"Enter the action: "<<endl<<"1.User registration\n2.Search area by ID\n3.Display area details\n4.Upadate records";
        cin>>reg_op;
        if(reg_op==1)
        {
            get_areadet();
        }
        else if(reg_op==2)
        {
            search_area();
        }
    }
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
        file<<endl<<id<<" "<<roof_len<<" "<<roof_wid<<" "<<roof_area<<" "<<roof_type<<" "<<user_location<<endl;
        file.close();
        cout<<"Registration successful!"<<endl;
        cout<<"Your Area ID is: "<<id<<endl;
        
    }
    int get_next_id()
    {
        ifstream file("user_area_det.txt");
        int id;
        int max_id=99;
        double len,wid,area;
        string type,location;
        while(file>>id>>len>>wid>>area>>type>>user_location)
        {
            if(id>max_id)
            {
                max_id=id;
            }
        }
        file.close();
        return max_id+1;
    }
    void search_area()
    {
        ifstream file("user_area_det.txt");
        if(!file)
        {
            cout<<"File cannot be opened! "<<endl;
            return;
        }
        int id,search_id;
        double len,wid,area;
        string type,location;
        bool found=false;
        cout<<"\nEnter the area ID to be searched: ";
        cin>>search_id;
        while(file>>id>>len>>wid>>area>>type>>location)
        {
            if(search_id==id)
            {
                cout<<"\nRECORD FOUND!"<<endl;
                cout<<"Area ID: "<<id<<endl;
                cout<<"Roof-top length: "<<len<<endl;
                cout<<"Roof-top width: "<<wid<<endl;
                cout<<"Roof-top area: "<<area<<endl;
                cout<<"Roof type: "<<type<<endl;
                cout<<"Area location: "<<location<<endl;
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
class rainfall_rec
{

};

class tank_details:protected area_details
{
    int tank_id,area_id;
    double tank_cap,avail_water,inflow,outflow;
    public:
    void get_tank()
    {
        cout<<"------Storage Tank Registraion--------"<<endl;
        tank_id=get_next_id();
        cout<<"\nEnter your AREA ID: ";
        cin>>area_id;
        cout<<"\nEnter the total tank capacity(in litres): ";
        cin>>tank_cap;
        cout<<"\nEnter the initial available water capacity(in litres): ";
        cin>>avail_water;
        if(tank_cap<=0 || avail_water<0 || avail_water>tank_cap)
        {
            cout<<"\nInvalid tank capacity or water level!!";
            return;
        }
        inflow=0;
        outflow=0;
        ofstream file("tank.txt",ios::app);
        file<<tank_id<<" "<<area_id<<" "<<tank_cap<<" "<<avail_water<<" "<<inflow<<" "<<outflow<<endl;
        file.close();
        cout<<"\nTANK REGISTERED SUCCESSFULLY!";
        cout<<"\nTank ID: "<<tank_id;
    }
    void add_water()
    {


    }
};

int main()
{
    area_details area_obj;
    tank_details tank;
    int option;
    do{
       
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
                area_obj.area_reg_menu();
                break;
                case 2:

                case 4:
                tank.get_tank();
                break;
            }
        }
    }while(option>=1 && option<7);
    return  0;
}
