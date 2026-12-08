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
        do{
            cout<<"Enter option: "<<endl<<"1.Register Building"<<endl<<"2.Search Building"<<endl<<"3.Display Building"<<endl<<"4.Upadate records"<<endl<<"5.Back"<<endl;
            if(!(cin>>reg_op))
            {
                cin.clear();
                cin.ignore(10000,'\n');
                cout<<"\nInvalid option.\n";
                continue;
            }
            switch(reg_op)
            {
                case1:
                get_areadet();
                break;

                case 2:
                search_area();
                break;

                case 3:
                disp_area();
                break;

                case 4:
                update_area();
                break;

                case 5:break;

                default:
                cout<<"\nInvalid option.\n";
                
            }
        }while(reg_op!=5);
        
    }

    static int get_next_id(filename)
    {
        ifstream file(filename);
        int id;
        int max_id=0;
        double len,wid,area;
        string type,loc;
        while(file>>id>>len>>wid>>area>>type>>loc)
        {
            max_id=max(max_id,id);
        }
        return max_id+1;
    }

    
    void get_areadet()
    {
        try
        {
            area_id=get_next_id();
            

            cout<<"=========Collection Area Registratiion============"<<endl;
            cout<<"Enter the length of your buliding roof(in m): ";
            cin>>roof_len;

            cout<<"\nEnter the width of the roof top(in m): ";
            cin>>roof_wid;
            if(cin.fail() || roof_len<=0 || roof_wid<=0)
            {
                throw runtime_error("Invalid roof dimensions!");
            }

            cout<<"\nEnter the roof type(Concrete/Tile/Metal): ";
            cin>>roof_type;
            
            cout<<"\nEnter location: ";
            cin>>user_location;

            if(roof_type!="Concrete" && roof_type!="Tile" && roof_type!=Metal)
            {
                throw runtime_error("Invalid roof type");
            }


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
            cout<<"Roof area: "<<roof_area<<" sq.m\n";
        }
        catch( const exception &e)
        {
            cout<<"\nError: "<<e.what()<<endl;
            if(cin.fail())
            {
                cin.clear();
                cin.ignore(10000,'\n');
            }
        }
        
    }
    
    
    void search_area()
    {
        ifstream file("user_area_det.txt");
        if(!file)
        {
            cout<<"No  building records available! "<<endl;
            return;
        }

        int id,search_id;
        double len,wid,area;
        string type,location;
        bool found=false;

        cout<<"\nEnter the area ID to be searched: ";
       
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
        if(!found)
        {
            cout<<"\nRECORD NOT FOUND!!"<<endl;
        }
        file.close();
    }


    void disp_area()
    {
        ifstream file ("user_area_det.txt");
        int id;
        double len,wid,area;
        string type,loc;
        bool  found=false;

        while(file>>id>>len>>wid>>area>>type>>loc)
        {
            found=true;
            cout<<"\nRECORD FOUND!"<<endl;
            cout<<"Area ID: "<<id<<endl;
            cout<<"Roof-top length: "<<len<<endl;
            cout<<"Roof-top width: "<<wid<<endl;
            cout<<"Roof-top area: "<<area<<endl;
            cout<<"Roof type: "<<type<<endl;
            cout<<"Area location: "<<location<<endl;
        }
        if(!found)
        {
            cout<<"\nNo records available.\n";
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

        cout<<"\nEnter Area ID to update: ";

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

                if(!cin || len<=0 || wid<=0)
                {
                    cout<<"\nInvalid dimensions.\n";
                    cin.clear();
                    cin.ignore(10000,'\n');
                    file.close();
                    temp.close();
                    remove("temp.txt");
                    return;
                }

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

        if(!found)
        {
            cout<<"\nArea ID not found.\n";
            remove("temp.txt");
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

    int generate_id()
    {
        ifstream file("rainfall.txt");
        int id,a;
        double rain;
        string date,loc;
        int max_id=0;

        while(file>>id>>a>>date>>loc>>rain)
        {
            max_id=max(max_id,id);
        }
        return max_id+1;
    }

    public:
    void get_rain()
    {
        try{

        cout<<"\n-------Rainfall Record-------";
        rain_id=generate_id();

        cout<<"\nEnter the Area ID: ";
        if(!(cin>>area_id) || area_id<=0)
        {
            throw runtime_error("Invalid Area ID");
        }

        ifstream check("user_area_det.txt");
        int id;
        double len,wid,area;
        string type,loc;
        bool=false;

        while(check>>id>>len>>wid>>area>>type>>loc)
        {
            if(id==area_id)
            {
                found=true;
            }
            check.close();
        }

        if(!found)
        {
            throw runtime_error("Area ID does not exist");
        }

        cout<<"\nEnter the date (DD-MM-YYYY): ";
        cin>>date;

        cout<<"\nEnter the location: ";
        cin>>location;

        cout<<"\nEnter the rainfall in mm: ";
        cin>>rainfall;

        if(!(cin>>rainfall) || rainfall<=0)
        {
            throw runtime_error("Invalid rainfall value");
        }

        ofstream file("rainfall.txt",ios::app);
        if(!file)
        {
            throw runtime_error("Unable to open rainfall file");
        }
        file<<rain_id<<" "<<area_id<<" "<<date<<" "<<location<<" "<<rainfall<<endl;

        cout<<"\nRAINFALL RECORD REGISTERED SUCCESSFULLY!!";
        cout<<"\nRainfall ID: "<<rain_id;
        file.close();
        }

        catch(const exception &e)
        {
            cout<<"\nError: "e.what()<<endl;

            if(cin.fail())
            {
                cin.clear();
                cin.ignore(10000,'\n');
            }
        }
    }
    
    void search()
    {
        ifstream file("rainfall.txt");

        int id,a;
        double r;
        string d,l;
        int search_id;
        bool found=false;

        cout<<"\nEnter Rainfall ID: ";
        cin>>search_id
    }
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
/ ================= WATER USAGE =================

class water_use
{
private:
    int use_id, tank_id;
    string date, purpose;
    double quantity;

    int generate_id()
    {
        ifstream file("usage.txt");

        int id, tid;
        string d, p;
        double q;
        int max_id = 0;

        while(file >> id >> tid >> d >> p >> q)
            max_id = max(max_id, id);

        return max_id + 1;
    }

public:
    void get_usage()
    {
        try
        {
            use_id = generate_id();

            cout << "\nEnter Tank ID: ";
            if(!(cin >> tank_id))
                throw runtime_error("Invalid Tank ID");

            cout << "Enter date: ";
            cin >> date;

            cout << "\nSelect purpose:";
            cout << "\n1. Gardening";
            cout << "\n2. Cleaning";
            cout << "\n3. Washing";
            cout << "\n4. Other";
            cout << "\nEnter option: ";

            int op;
            cin >> op;

            switch(op)
            {
                case 1: purpose = "Gardening"; break;
                case 2: purpose = "Cleaning"; break;
                case 3: purpose = "Washing"; break;
                case 4: purpose = "Other"; break;
                default:
                    throw runtime_error("Invalid purpose");
            }

            cout << "Enter water quantity in litres: ";
            if(!(cin >> quantity) || quantity <= 0)
                throw runtime_error("Invalid quantity");

            ifstream file("tank.txt");
            ofstream temp("temp.txt");

            int id, area;
            double cap, water, in, out;
            bool found = false;

            while(file >> id >> area >> cap >> water >> in >> out)
            {
                if(id == tank_id)
                {
                    found = true;

                    if(quantity > water)
                        throw runtime_error("Insufficient water in tank");

                    water -= quantity;
                    out += quantity;
                }

                temp << id << " " << area << " "
                     << cap << " " << water << " "
                     << in << " " << out << endl;
            }

            file.close();
            temp.close();

            if(!found)
            {
                remove("temp.txt");
                throw runtime_error("Tank ID not found");
            }

            remove("tank.txt");
            rename("temp.txt", "tank.txt");

            ofstream usage("usage.txt", ios::app);

            usage << use_id << " " << tank_id << " "
                  << date << " " << purpose << " "
                  << quantity << endl;

            usage.close();

            cout << "\nWater usage registered successfully!";
            cout << "\nUsage ID: " << use_id << endl;
        }
        catch(const exception &e)
        {
            cout << "\nError: " << e.what() << endl;
        }
    }

    void display_usage()
    {
        ifstream file("usage.txt");

        int id, tid;
        string d, p;
        double q;
        bool found = false;

        while(file >> id >> tid >> d >> p >> q)
        {
            found = true;

            cout << "\nUsage ID: " << id
                 << "\nTank ID: " << tid
                 << "\nDate: " << d
                 << "\nPurpose: " << p
                 << "\nQuantity: " << q << " litres\n";
        }

        if(!found)
            cout << "\nNo usage records available.\n";

        file.close();
    }

    void usage_menu()
    {
        int op;

        do
        {
            cout << "\n1. Register Water Usage";
            cout << "\n2. Display Usage";
            cout << "\n3. Back";
            cout << "\nEnter option: ";
            cin >> op;

            switch(op)
            {
                case 1: get_usage(); break;
                case 2: display_usage(); break;
                case 3: break;
                default: cout << "\nInvalid option.\n";
            }

        }while(op != 3);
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
