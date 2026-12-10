#include<iostream>
#include<stdexcept>
#include<fstream>
#include<string>
#include<iomanip>
using namespace std;

// ================= BUILDING DETAILS =================
class buildingDetails
{
private:
    static int area_count;
    int area_id;
    double roof_area, roof_len, roof_wid;
    string roof_type, user_location;

public:
    buildingDetails()
    {
        area_id = 0;
        roof_area = roof_len = roof_wid = 0;
        roof_type = "";
        user_location = "";
    }

    static int get_next_id()
    {
        ifstream file("user_area_det.txt");
        int id, max_id = 0;
        double len, wid, area;
        string type, loc;

        while(file >> id >> len >> wid >> area >> type >> loc)
            max_id = max(max_id, id);

        return max_id + 1;
    }

    void get_areadet()
    {
        try
        {
            area_id = get_next_id();

            cout << "\nEnter roof length: ";
            if(!(cin >> roof_len) || roof_len <= 0)
                throw runtime_error("Invalid roof length");

            cout << "Enter roof width: ";
            if(!(cin >> roof_wid) || roof_wid <= 0)
                throw runtime_error("Invalid roof width");

            cout << "Enter roof type (Concrete/Tile/Metal): ";
            cin >> roof_type;

            cout << "Enter location: ";
            cin >> user_location;

            if(roof_type != "Concrete" &&
               roof_type != "Tile" &&
               roof_type != "Metal")
                throw runtime_error("Invalid roof type");

            roof_area = roof_len * roof_wid;

            ofstream file("user_area_det.txt", ios::app);

            if(!file)
                throw runtime_error("Unable to open file");

            file << area_id << " " << roof_len << " "
                 << roof_wid << " " << roof_area << " "
                 << roof_type << " " << user_location << endl;

            cout << "\nBuilding registered successfully!";
            cout << "\nArea ID: " << area_id;
            cout << "\nRoof area: " << roof_area << " sq.m\n";
        }
        catch(const exception &e)
        {
            cout << "\nError: " << e.what() << endl;
            if(cin.fail())
            {
                cin.clear();
                cin.ignore(10000, '\n');
            }
        }
    }

    void search_area()
    {
        ifstream file("user_area_det.txt");

        if(!file)
        {
            cout << "\nNo building records available.\n";
            return;
        }

        int search_id, id;
        double len, wid, area;
        string type, loc;
        bool found = false;

        cout << "\nEnter Area ID: ";
        if(!(cin >> search_id))
        {
            cout << "Invalid ID.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            return;
        }

        while(file >> id >> len >> wid >> area >> type >> loc)
        {
            if(id == search_id)
            {
                cout << "\nArea ID: " << id;
                cout << "\nRoof length: " << len;
                cout << "\nRoof width: " << wid;
                cout << "\nRoof area: " << area;
                cout << "\nRoof type: " << type;
                cout << "\nLocation: " << loc << endl;
                found = true;
                break;
            }
        }

        if(!found)
            cout << "\nRecord not found.\n";

        file.close();
    }

    void disp_area()
    {
        ifstream file("user_area_det.txt");

        int id;
        double len, wid, area;
        string type, loc;
        bool found = false;

        while(file >> id >> len >> wid >> area >> type >> loc)
        {
            found = true;
            cout << "\nID: " << id
                 << "\nLength: " << len
                 << "\nWidth: " << wid
                 << "\nArea: " << area
                 << "\nType: " << type
                 << "\nLocation: " << loc << endl;
        }

        if(!found)
            cout << "\nNo records available.\n";

        file.close();
    }

    void update_area()
    {
        ifstream file("user_area_det.txt");
        ofstream temp("temp.txt");

        if(!file || !temp)
        {
            cout << "\nFile opening error.\n";
            return;
        }

        int search_id, id;
        double len, wid, area;
        string type, loc;
        bool found = false;

        cout << "\nEnter Area ID to update: ";
        cin >> search_id;

        while(file >> id >> len >> wid >> area >> type >> loc)
        {
            if(id == search_id)
            {
                found = true;

                cout << "Enter new length: ";
                cin >> len;

                cout << "Enter new width: ";
                cin >> wid;

                if(!cin || len <= 0 || wid <= 0)
                {
                    cout << "\nInvalid dimensions.\n";
                    cin.clear();
                    cin.ignore(10000, '\n');
                    file.close();
                    temp.close();
                    remove("temp.txt");
                    return;
                }

                cout << "Enter new roof type: ";
                cin >> type;

                cout << "Enter new location: ";
                cin >> loc;

                area = len * wid;
            }

            temp << id << " " << len << " " << wid
                 << " " << area << " " << type
                 << " " << loc << endl;
        }

        file.close();
        temp.close();

        if(!found)
        {
            cout << "\nArea ID not found.\n";
            remove("temp.txt");
            return;
        }

        remove("user_area_det.txt");
        rename("temp.txt", "user_area_det.txt");

        cout << "\nBuilding details updated successfully.\n";
    }

    void area_reg_menu()
    {
        int op;

        do
        {
            cout << "\n1. Register Building";
            cout << "\n2. Search Building";
            cout << "\n3. Display Buildings";
            cout << "\n4. Update Building";
            cout << "\n5. Back";
            cout << "\nEnter option: ";

            if(!(cin >> op))
            {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "\nInvalid option.\n";
                continue;
            }

            switch(op)
            {
                case 1: get_areadet(); break;
                case 2: search_area(); break;
                case 3: disp_area(); break;
                case 4: update_area(); break;
                case 5: break;
                default: cout << "\nInvalid option.\n";
            }

        }while(op != 5);
    }
};

int buildingDetails::area_count = 1;

// ================= RAINFALL RECORDS =================

class rainfall_rec
{
private:
    int rain_id, area_id;
    double rainfall;
    string date, location;

    int generate_id()
    {
        ifstream file("rainfall.txt");

        int id, a;
        double r;
        string d, l;
        int max_id = 0;

        while(file >> id >> a >> d >> l >> r)
            max_id = max(max_id, id);

        return max_id + 1;
    }

public:
    void get_rain()
    {
        try
        {
            rain_id = generate_id();

            cout << "\nEnter Area ID: ";
            if(!(cin >> area_id) || area_id <= 0)
                throw runtime_error("Invalid Area ID");

            ifstream check("user_area_det.txt");
            int id;
            double len, wid, area;
            string type, loc;
            bool found = false;

            while(check >> id >> len >> wid >> area >> type >> loc)
            {
                if(id == area_id)
                    found = true;
            }
            check.close();

            if(!found)
                throw runtime_error("Area ID does not exist");

            cout << "Enter date (DD-MM-YYYY): ";
            cin >> date;

            cout << "Enter location: ";
            cin >> location;

            cout << "Enter rainfall in mm: ";
            if(!(cin >> rainfall) || rainfall <= 0)
                throw runtime_error("Invalid rainfall value");

            ofstream file("rainfall.txt", ios::app);

            if(!file)
                throw runtime_error("Unable to open rainfall file");

            file << rain_id << " " << area_id << " "
                 << date << " " << location << " "
                 << rainfall << endl;

            cout << "\nRainfall registered successfully.";
            cout << "\nRainfall ID: " << rain_id << endl;
        }
        catch(const exception &e)
        {
            cout << "\nError: " << e.what() << endl;

            if(cin.fail())
            {
                cin.clear();
                cin.ignore(10000, '\n');
            }
        }
    }

    void search()
    {
        ifstream file("rainfall.txt");

        int id, a;
        double r;
        string d, l;
        int search_id;
        bool found = false;

        cout << "\nEnter Rainfall ID: ";
        cin >> search_id;

        while(file >> id >> a >> d >> l >> r)
        {
            if(id == search_id)
            {
                cout << "\nRainfall ID: " << id;
                cout << "\nArea ID: " << a;
                cout << "\nDate: " << d;
                cout << "\nLocation: " << l;
                cout << "\nRainfall: " << r << " mm\n";

                found = true;
                break;
            }
        }

        if(!found)
            cout << "\nRainfall record not found.\n";

        file.close();
    }

    void display()
    {
        ifstream file("rainfall.txt");

        int id, a;
        double r;
        string d, l;
        bool found = false;

        while(file >> id >> a >> d >> l >> r)
        {
            found = true;
            cout << "\nRainfall ID: " << id
                 << "\nArea ID: " << a
                 << "\nDate: " << d
                 << "\nLocation: " << l
                 << "\nRainfall: " << r << " mm\n";
        }

        if(!found)
            cout << "\nNo rainfall records available.\n";

        file.close();
    }

    void rain_menu()
    {
        int op;

        do
        {
            cout << "\n1. Add Rainfall";
            cout << "\n2. Search Rainfall";
            cout << "\n3. Display Rainfall";
            cout << "\n4. Back";
            cout << "\nEnter option: ";
            cin >> op;

            switch(op)
            {
                case 1: get_rain(); break;
                case 2: search(); break;
                case 3: display(); break;
                case 4: break;
                default: cout << "\nInvalid option.\n";
            }

        }while(op != 4);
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



//==========TANK MANAGEMENT==========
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
            max_id=max(max_id,id);
        }
        return max_id+1;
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
            if(!(cin>>area_id)|| area_id<=0)
            {
                throw runtime_error ("Invalid Area ID");
            }
            
            cout<<"Enter Tank Capacity in litres: ";
            if(!(cin>>tank_cap) || tank_cap<=0)
            {
                throw runtime_error("Invalid Capacity");
            }
            if(tank_cap<=0)
            {
                throw runtime_error("Capacity must be greater than zero");
            }
            cout<<"Enter Initial water level: ";
            if(!(cin>>avail_water))
            {
                throw runtime_error("Invalid Initial water level");
            }
            if(avail_water<0 || avail_water>tank_cap)
            {
                throw runtime_error("Water level exceeds tank capacity");
            }
            tank_id=generate_id();
            
            inflow=0;
            outflow=0;

            ofstream file("tank.txt",ios::app);
            if(!file)
            {
                throw runtime_error("Unable to open tank file");
            }
            file<<tank_id<<" "<<area_id<<" "<<tank_cap<<" "<<avail_water<<" "<<inflow<<" "<<outflow<<endl;
            file.close();
            cout<<"\nTank registered successfully!";
            cout<<"\nTank ID: "<<tank_id<<endl;

        }
        catch(const exception &msg)
        {
            cout<<"\nError: "<<msg.what()<<endl;
        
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
            
            ifstream processed("process_rain.txt");
            int pro_id;
            while(processed>>pro_id)
            {
                if(pro_id==search_rid)
                {
                    throw "Rainfall already processed";
                }
            }
            processed.close();
            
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

            if(!found)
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
            double coeff;
            if(type=="Concrete")
            {
                coeff=0.80;
            }
            else if(type=="Tile")
            {
                coeff=0.75;
            }
            else if(type=="Metal")
            {
                coeff=0.90;
            }
            else{
                coeff=0.80;
            }
            // 1mm rainfall on 1 sq.m =1 litre

            double collected=rainfall*area*coeff;

            ifstream tank_file("tank.txt");
            ofstream temp("temp.txt");

            int tid,t_aid;
            double cap,water,in,out;
            bool tank_found=false;

            while(tank_file>>tid>>t_aid>>cap>>water>>in>>out)
            {
                if(t_aid==a_id && !tank_found)
                {
                    tank_found=true;
                    double space=cap-water;
                    double actual=min(collected,space);
                    double overflow=collected-actual;

                    water+=actual;
                    in+=actual;

                    cout<<"\nRainwater collected: "<<collected<<" litres";
                    cout<<"\nWater stored: "<<actual<<" litres";
                    cout<<"\nOverflow: "<<overflow<<" litres\n";
                }
                temp<<tid<<" "<<t_aid<<" "<<cap<<" "<<water<<" "<<in<<" "<<out<<endl;

            }
            tank_file.close();
            temp.close();

            if(!tank_found)
            {
                remove("temp.txt");
                throw "No tank registered for this area";
            }
            remove("tank.txt");
            rename("temp.txt","tank.txt");

            ofstream process("process_rain.txt",ios::app);
            process<<search_rid<<endl;

            process.close();

        }    
        
        catch(const char* msg)
        {
            cout<<"\nError: "<<msg<<endl;
        }

    }

    void display_tank()
    {
        ifstream file("tank.txt");

        int id,area;
        double cap,water,in,out;
        bool found=false;

        while(file>>id>>area>>cap>>water>>in>>out)
        {
            found=true;
            cout<<"\nTank ID: "<<id<<"\nArea ID: "<<area<<"\nCapacity: "<<cap<<"\nAvailable water: "<<water<<"\nTotal inflow: "<<in<<"\nTotal outflow: "<<endl;
        }

        if(!found)
        {
            cout<<"\nNo tank records available.\n";
        }
        file.close();
    }

    void tank_menu()
    {
        int op;
        do{
            cout<<"\n1.Register Tank";
            cout<<"\n2.Calculate Rainwater inflow";
            cout<<"\n3.Display Tank Details";
            cout<<"\n4.Back";
            cout<<"\nEnter option: ";
            cin>>op;

            switch(op)
            {
                case 1:
                get_tank();
                break;

                case 2:
                calculate_in();
                break;

                case 3:
                display_tank();
                break;

                case 4:break;
                default:
                cout<<"\nInvalid option.\n";
            }
        }while(op!=4);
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

// ================= MAINTENANCE MANAGEMENT =================

class maintenanceAmount
{
private:
    int maintenance_id, filter_id;
    string date, description;
    double amount;

    int generate_id()
    {
        ifstream file("maintenance.txt");

        int id, fid;
        string d, desc;
        double amt;
        int max_id = 0;

        while(file >> id >> fid >> d >> desc >> amt)
            max_id = max(max_id, id);

        return max_id + 1;
    }

public:
    void add_maintenance()
    {
        try
        {
            maintenance_id = generate_id();

            cout << "\nEnter Filter ID: ";
            cin >> filter_id;

            ifstream check("filter.txt");

            int id, area;
            double cap;
            string type, status;
            bool found = false;

            while(check >> id >> area >> type >> cap >> status)
                if(id == filter_id)
                    found = true;

            check.close();

            if(!found)
                throw runtime_error("Filter ID not found");

            cout << "Enter maintenance date: ";
            cin >> date;

            cout << "Enter description (single word): ";
            cin >> description;

            cout << "Enter maintenance amount: ";

            if(!(cin >> amount) || amount < 0)
                throw runtime_error("Invalid maintenance amount");

            ofstream file("maintenance.txt", ios::app);

            file << maintenance_id << " " << filter_id
                 << " " << date << " " << description
                 << " " << amount << endl;

            file.close();

            cout << "\nMaintenance record added successfully.";
            cout << "\nMaintenance ID: " << maintenance_id << endl;
        }
        catch(const exception &e)
        {
            cout << "\nError: " << e.what() << endl;
        }
    }

    void display_maintenance()
    {
        ifstream file("maintenance.txt");

        int id, fid;
        string d, desc;
        double amt;
        bool found = false;

        while(file >> id >> fid >> d >> desc >> amt)
        {
            found = true;

            cout << "\nMaintenance ID: " << id
                 << "\nFilter ID: " << fid
                 << "\nDate: " << d
                 << "\nDescription: " << desc
                 << "\nAmount: Rs." << amt << endl;
        }

        if(!found)
            cout << "\nNo maintenance records available.\n";

        file.close();
    }

    void maintenance_menu()
    {
        int op;

        do
        {
            cout << "\n1. Add Maintenance";
            cout << "\n2. Display Maintenance";
            cout << "\n3. Back";
            cout << "\nEnter option: ";
            cin >> op;

            switch(op)
            {
                case 1: add_maintenance(); break;
                case 2: display_maintenance(); break;
                case 3: break;
                default: cout << "\nInvalid option.\n";
            }

        }while(op != 3);
    }
};


// ================= PERFORMANCE REPORT =================

class performanceReport
{
public:
    void generate_report()
    {
        double total_rainfall = 0;
        double total_usage = 0;
        double total_capacity = 0;
        double total_water = 0;
        double total_maintenance = 0;

        ifstream rain("rainfall.txt");

        int id, area;
        double rainfall;
        string date, location;

        while(rain >> id >> area >> date >> location >> rainfall)
            total_rainfall += rainfall;

        rain.close();

        ifstream usage("usage.txt");

        int uid, tid;
        double quantity;
        string d, purpose;

        while(usage >> uid >> tid >> d >> purpose >> quantity)
            total_usage += quantity;

        usage.close();

        ifstream tank("tank.txt");

        double cap, water, in, out;

        while(tank >> id >> area >> cap >> water >> in >> out)
        {
            total_capacity += cap;
            total_water += water;
        }

        tank.close();

        ifstream maintenance("maintenance.txt");

        while(maintenance >> id >> area >> d >> purpose >> quantity)
            total_maintenance += quantity;

        maintenance.close();

        cout << "\n========== OVERALL PERFORMANCE REPORT ==========";

        cout << "\nTotal recorded rainfall: "
             << total_rainfall << " mm";

        cout << "\nTotal water usage: "
             << total_usage << " litres";

        cout << "\nTotal tank capacity: "
             << total_capacity << " litres";

        cout << "\nCurrent stored water: "
             << total_water << " litres";

        cout << "\nTotal maintenance amount: Rs."
             << total_maintenance;

        cout << "\n================================================\n";
    }
};

int main()
{
    buildingDetails area_obj;
    rainfall_rec rain_obj;
    filterManage filter_obj;
    tankmanage tank_obj;
    water_use useage_obj;
    maintenanceAmount main_obj;
    performanceReport report_obj;

    int option;
    do{
        cout<<"\n================RAINWATER HARVESTING MANAGEMENT SYSTEM===============";
        cout<<"\n1.Collection Area Information";
        cout<<"\n2.Rainfall Records";
        cout<<"\n3.Filter Management";
        cout<<"\n4.Storage Tank Details";
        cout<<"\n5.Rainwater Usage Information";
        cout<<"\n6.Maintenance Management";
        cout<<"\n7.Overall Performance Report";
        cout<<"\n8.Exit";
        cout<<"\nEnter your option: ";
        if(!(cin>>option))
        {
            cin.clear();
            cin.ignore(10000,'\n');
            cout<<"\nInvalid Input.Enter a number.\n";
            continue;
        }
        switch(option){
            case 1:
            area_obj.area_reg_menu();
            break;

            case 2:
            rain_obj.rain_menu();
            break;

            case 3:
            filter_obj.filter_menu();
            break;

            case 4:
            tank_obj.tank_menu();
            break;

            case 5:
            usage_obj.usage_menu();
            break;

            case 6:
            main_obj.maintanence_menu();
            break;

            case 7:
            report_obj.generate_report();
            break;

            case 8:
            cout<<"\nThank you for using the system!\n";
            break;

            default:
            cout<<"\nINVALID OPTION! Please try again.\n";

            
    }while(option!=8);
    return 0;
            
}
    
