#include<iostream>
#include<vector>
#include<string>
#include<fstream>

using namespace std;


class buildingDetails
{
    private:
    static int area_count;
    int area_id;
    double roof_area,roof_len,roof_wid;
    string roof_type,user_location;

    public:
    //Constuctor
    buildingDetails()
    {
        area_id=0;
        roof_area=0;
        roof_len=0;
        roof_wid=0;
        roof_type="";
        location="";
    }
    
    void area_reg_menu()
    {
        int reg_op;
        cout<<"Enter the action: "<<endl<<"1.User registration\n2.Search area by ID
        \n3.Display area details\n4.Upadate records";
        cin>>reg_op;

        if(reg_op==1)
        {
            get_areadet();
        }
        else if(reg_op==2)
        {
            search_area();
        }
        else if(reg_op==3)
        {
            disp_area();
        }
        else if(reg_op==4)
        {
            up
        }
    }

    static void get_next_id()
    {
        ifstream file("user_area_det.txt");
        int id;
        int max_id=0;
        double len,wid,area;
        string type,loc;
        while(file>>id>>len>>wid>>area>>type>>loc)
        {
            if(id>max_id)
            {
                max_id=id;
            }
            file.ignore(1000,'\n');
        }
        file.close();
        area_count=max_id+1;
    }

    
    void get_areadet()
    {
        try
        {
            get_next_id();
            area_id=area_count++;

            cout<<"=========Collection Area Registratiion============"<<endl;
            cout<<"Enter the length of your buliding roof(in m): ";
            cin>>roof_len;

            cout<<"\nEnter the width of the roof top(in m): ";
            cin>>roof_wid;
            if(cin.fail() || roof_len<=0 || roof_wid<=0)
            {
                throw runtime_error("Invalid roof dimensions!");
            }

            cout<<"\nEnter thr roof type whether Concrete or Tile: ";
            cin>>roof_type;
            
            cout<<"\nEnter your location: ";
            cin>>user_location;

            //Roof area calculation
            roof_area=roof_len*roof_wid;

            ofstream file("user_area_det.txt",ios::app);
            if(!file)
            {
                throw runtime_error("Unable to open file!");
            }

            file<<area_id<<" "<<roof_len<<" "<<roof_wid<<" "<<roof_area<<" "<<roof_type<<" "<<user_location<<endl;
            file.close();

            cout<<"Registration successful!"<<endl;
            cout<<"Your Area ID is: "<<id<<endl;
        }
        catch(exception &e)
        {
            cout<<"\nError: "<<e.what()<<endl;
        }
        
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
        if(found==false)
        {
            cout<<"RECORD NOT FOUND!!"<<endl;
        }
        file.close();
    }

    void update_area()
    {
        ifstream file("user_area_det.txt");
        if(!file)
        {
            cout<<"\nFile not found!";
            return;
        }
        
        ofstream file_out("temp.txt");
        int search_id,id;
        string name,type,loc;
        double len,wid;
        bool found=false;
    }
};
class rainfall_rec
{
    int rain_id,araa_id;
    double rainfall;
    string date,location;

    public:
    void get_rain()
    {
        cout<<"\n-------Rainfall Record-------";
        rain_id=get_next_id("rainfall.txt");

        cout<<"\nEnter the Area ID: ";
        cin>>area_id;

        cout<<"\nEnter the date (DD-MM-YYYY): ";
        cin>>date;

        cout<<"\nEnter the location: ";
        cin>>location;

        cout<<"\nEnter the rainfall in mm: ";
        cin>>rainfall;

        if(rainfall<=0)
        {
            cout<<"Invalid Rainfsll Value!";
            return;
        }

        ofstream file("rainfall.txt",ios::app);
        file<<rain_id<<" "<<area_id<<" "<<date<<" "<<location<<" "<<rainfall<<endl;
        file.close();

        cout<<"\nRAINFALL RECORD REGISTERED SUCCESSFULLY!!";
        cout<<"\nRainfall ID: "<<rain_id;
    }
    void search
};

class tank_details:public rec_details
{
    int area_i,tank_id;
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
    double calculate_in(int area_id)
    {
        ifstream rain_file("rainfall.txt");

        int rain_id,a_id;
        double rainfall;
        string date,location;
        int search_rid;

        cout<<"\nEnter Rainfall ID: ";
        cin>>search_rid;

        bool found=false;
        while(rain_file>>rain_id>>a_id>>date>>location>>rainfall)
        {
            if(rain_id==search_rid && a_id==area_id)
            {
                found=true;
                break;
            }
        }

        rain_file.close();
        if(found==false)
        {
            cout<<"\nRainfall record not found for this area!";
            return -1;
        }

        ifstream area_file("user_area_det.txt");
        int id;
        double len,wid,area;
        string type,loc;



    }
};
class water_use
{
    int use_id,tank_id;
    string date;
    double num;
    vector<double>used_water;
    vector<string>purpose={"Watering plants","Washing cloths","Cleaning vehicle"};

    public:
    void get_usage()
    {
        cout<<"\n--------Water Usage Registration----------";
        use_id=get_next_id("usage.txt");

        cout<<"\nEnter Tank ID: ";
        cin>>tank_id;

        cout<<"\nEnter date: ";
        cin>>date;
        
        cout<<"\nEnter the water consumed for each purpose: "<<endl;
        
        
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
