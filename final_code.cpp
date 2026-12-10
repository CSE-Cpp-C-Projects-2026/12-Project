#include<iostream>
#include<stdexcept>
using namespace std;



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