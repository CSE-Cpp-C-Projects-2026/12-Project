#include<iostream>
#include<vector>
#include<string>
#include<stdexcept>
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
        user_location="";
    }
    
    void area_reg_menu()
    {
        int reg_op;
        cout<<"Enter the action: "<<endl<<"1.User registration"<<endl<<"2.Search area by ID"<<endl<<"3.Display area details"<<endl<<"4.Upadate records";
        cin>>reg_op;

        if(reg_op==1)
        {
            get_areadet();
        }
        else if(reg_op==2)
        {
            search_area();
        }
        /*else if(reg_op==3)
        {
            disp_area();
        }*/
        else if(reg_op==4)
        {
            update_area();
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
            cout<<"Your Area ID is: "<<area_id<<endl;
        }
        catch( const exception &e)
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
        if(!(cin>>search_id))
        {
            cout<<"Invalid Area ID.\n";
            cin.clear();
            cin.ignore(10000,'\n');
            return;
        }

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
        if(!file_out)
        {
            cout<<"\nUnable to create temporary file.";
            file_out.close();
            return;
        }
        int search_id,id;
        string type,loc;
        double len,wid,area;
        bool found=false;
        bool valid=true;

        cout<<"\nEnter Area ID to modify: ";

        if(!(cin>>search_id))
        {
            cout<<"Invalid Area ID.\n";
            cin.clear();
            cin.ignore(10000,'\n');
            file.close();
            file_out.close();
            remove("temp.txt");
            return;
        }
        
        while(file>>id>>len>>wid>>area>>type>>loc)
        {
            if(id==search_id)
            {
                found=true;
                cout<<"\nEnter New roof length: ";
                cin>>len;

                cout<<"\nEnter New roof width: ";
                cin>>wid;

                area=len*wid;

                cout<<"\nEnter New roof type: ";
                cin>>type;

                cout<<"\nEnter New location: ";
                cin>>loc;
            }
            file_out<<id<<" "<<len<<" "<<wid<<" "<<" "<<area<<" "<<type<<" "<<" "<<loc<<endl;

        }
        file.close();
        file_out.close();

        if(!valid || !found)
        {
            remove("temp.txt");
            if(!found && valid)
            {
                cout<<"\nBuilding ID not found.\n";
            }
            return;
        }
        if(remove("user_area_det.txt") !=0 || rename("temp.txt","user_area_det.txt") !=0)
        {
            cout<<"\nFile update failed.Keep a backup of the original file.\n";
            return;
        }
        cout<<"\nBuilding details updated successfully.\n";

        
    }
};
int buildingDetails::area_count=1;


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
// ================= FILTER MANAGEMENT =================

class filterManage
{
private:
    int filter_id, area_id;
    string filter_type, status;
    double capacity;

    int generate_id()
    {
        ifstream file("filter.txt");

        int id, area;
        string type, stat;
        double cap;
        int max_id = 0;

        while(file >> id >> area >> type >> cap >> stat)
            max_id = max(max_id, id);

        return max_id + 1;
    }

public:
    void add_filter()
    {
        try
        {
            filter_id = generate_id();

            cout << "\nEnter Area ID: ";
            cin >> area_id;

            ifstream check("user_area_det.txt");

            int id;
            double len, wid, area;
            string type, loc;
            bool found = false;

            while(check >> id >> len >> wid >> area >> type >> loc)
                if(id == area_id)
                    found = true;

            check.close();

            if(!found)
                throw runtime_error("Unknown Area ID");

            cout << "Enter filter type: ";
            cin >> filter_type;

            cout << "Enter filter capacity in litres: ";
            if(!(cin >> capacity) || capacity <= 0)
                throw runtime_error("Invalid filter capacity");

            status = "Good";

            ofstream file("filter.txt", ios::app);

            if(!file)
                throw runtime_error("File opening error");

            file << filter_id << " " << area_id << " "
                 << filter_type << " " << capacity
                 << " " << status << endl;

            cout << "\nFilter registered successfully.";
            cout << "\nFilter ID: " << filter_id << endl;
        }
        catch(const exception &e)
        {
            cout << "\nError: " << e.what() << endl;
        }
    }

    void update_status()
    {
        ifstream file("filter.txt");
        ofstream temp("temp.txt");

        int search_id, id, area;
        double cap;
        string type, stat;
        bool found = false;

        cout << "\nEnter Filter ID: ";
        cin >> search_id;

        while(file >> id >> area >> type >> cap >> stat)
        {
            if(id == search_id)
            {
                found = true;

                cout << "Enter status (Good/Maintenance): ";
                cin >> stat;

                if(stat != "Good" && stat != "Maintenance")
                {
                    cout << "\nInvalid status.\n";
                    file.close();
                    temp.close();
                    remove("temp.txt");
                    return;
                }
            }

            temp << id << " " << area << " "
                 << type << " " << cap << " "
                 << stat << endl;
        }

        file.close();
        temp.close();

        if(!found)
        {
            cout << "\nFilter not found.\n";
            remove("temp.txt");
            return;
        }

        remove("filter.txt");
        rename("temp.txt", "filter.txt");

        cout << "\nFilter status updated successfully.\n";
    }

    void display()
    {
        ifstream file("filter.txt");

        int id, area;
        double cap;
        string type, stat;
        bool found = false;

        while(file >> id >> area >> type >> cap >> stat)
        {
            found = true;

            cout << "\nFilter ID: " << id
                 << "\nArea ID: " << area
                 << "\nType: " << type
                 << "\nCapacity: " << cap
                 << "\nStatus: " << stat << endl;
        }

        if(!found)
            cout << "\nNo filter records.\n";

        file.close();
    }

    void filter_menu()
    {
        int op;

        do
        {
            cout << "\n1. Add Filter";
            cout << "\n2. Update Filter Status";
            cout << "\n3. Display Filters";
            cout << "\n4. Back";
            cout << "\nEnter option: ";
            cin >> op;

            switch(op)
            {
                case 1: add_filter(); break;
                case 2: update_status(); break;
                case 3: display(); break;
                case 4: break;
                default: cout << "\nInvalid option.\n";
            }

        }while(op != 4);
    }
};


class tankmanage
{
    private:
    int area_id,tank_id;
    double tank_cap,avail_water,inflow,outflow;

    int generate_id()
    {
        ifstream file("tank.txt");
         
        int id,area;
        double cap,av_level,inflow,over;

        int max_id=0;
        while(file>>id>>area>>cap>>av_level>>inflow>>over)
        {
            if(id>max_id)
            {
                max_id=id;
            }
        }
        return max_id+1;
    }

    float get_coeff(string roof_type)
    {
        if(roof_type=="Concrete")
        {
            return 0.80;
        }
        else if(roof_type=="Tile")
        {
            return 0.75;
        }
        else if(roof_type=="Metal")
        {
            return 0.90;
        }
        else{
            return 0.80;
        }
    }

    bool rain_process(int searchID)
    {
        ifstream file("process_rain.txt");
        int id;

        while(file>>id)
        {

            if(id==searchID)
            {
                return true;
            }
        }
        return false;
    }
    public:
    void get_tank()
    {
        cout<<"------Storage Tank Registraion--------"<<endl;
        try
        {
            cout<<"\nEnter your AREA ID: ";
            if(!(cin>>area_id))
            {
                throw "Invalid Area ID";
            }
            
            cout<<"Enter Tank Capacity in litres: ";
            if(!(cin>>tank_cap))
            {
                throw "Invalid Capacity";
            }
            if(tank_cap<=0)
            {
                throw "Capacity must be greater than zero";
            }
            cout<<"Enter Initial water level: ";
            if(!(cin>>av_level))
            {
                throw "Initial water level";
            }
            if(av_level<0 || av_level>tank_cap)
            {
                throw "Water level exceeds tank capacity";
            }
            tank_id=generate_id();
            
            inflow=0;
            outflow=0;

            ofstream file("tank.txt",ios::app);
            if(!file)
            {
                throw "Unable to open tank file";
            }
            file<<tank_id<<" "<<area_id<<" "<<tank_cap<<" "<<av_level<<" "<<inflow<<" "<<outflow<<endl;
            file.close();
            cout<<"\nTank registered successfully!";
            cout<<"\nTank ID: "<<tank_id<<endl;

        }
        catch(const char* msg)
        {
            cout<<"\nError: "<<msg<<endl;
        
        }

    }
    void calculate_in()
    {
        int rain_id,a_id;
        float rainfall;
        string date,location;
        int search_rid;
        try{

            cout<<"\nEnter Rainfall ID: ";
            if(!(cin>>search_rid))
            {
                throw "Invalid Rainfall ID";
            }
            if(rain_process(search_rid))
            {
                throw "This rainfall record was already processed";
            }
            ifstream rain_file("rainfall.txt");

            if(!rain_file)
            {
                throw "Rainfall file not found";
            }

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
                throw "Rainfall record not found";
            }

            ifstream area_file("user_area_det.txt");
            int id;
            double len,wid,area;
            string type,loc;
            bool area_found=false;

            while(area_file>>id>>len>>wid>>area>>type>>loc)
            {
                if(id==a_id)
                {
                    area_found=true;
                    break;
                }
            }
            area_file.close();

            if(!area_found)
            {
                throw "Building details not found";
            }

            ifstream filter_file("filter.txt");
            if(!filter_file)
            {
                throw "Filter file not found";
            }
            int fil_id,fil_area;
            string fil_type,status;
            double fil_cap;
            bool fil_found=false;

            while(filter_file>>fil_id>>fil_area>>fil_type>>fil_cap>>status)
            {
                if(fil_area==area_id && status=="Good")
                {
                    fil_found=true;
                    break;
                }
            }
            filter_file.close();
            if(!fil_found)
            {
                throw "No working filter found for this Area ID";
            }

            //Calculate collected rainwater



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
    buildingDetails area_obj;
    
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
                
            }
        }
    }while(option>=1 && option<7);
    return  0;
}
