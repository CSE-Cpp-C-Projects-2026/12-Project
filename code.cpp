#include<iostream>
#include<vector>
#include<string>
#include<fstream>
using namespace std;
class area_details
{
    public:
    static int area_id;
    double roof_area,roof_len,roof_wid;
    string roof_type,user_location;
    void get_areadet()
    {
        
        cout<<"=========Buliding Area Registratiion============"<<endl;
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
        area_id++;
        ofstream file("user_area_det.txt",ios::app);
        file<<area_id<<" || "<<roof_len<<" || "<<roof_wid<<" || "<<roof_area<<endl;
        
    }
    void search_area()
    {
        ifstream file("user_area_det.txt");
        int search_id;
        bool found=false;
        cout<<"\nEnter the area ID to be searched: ";
        cin>>search_id;
        while(file>>area_id>>roof_len>>roof_wid>>roof_area)
        {
            if(search_id==area_id)
            {
                cout<<"\nRECORD FOUND!"<<endl;
                cout<<"Area ID: "<<area_id<<endl;
                cout<<"Roof-top length: "<<roof_len<<endl;
                cout<<"Roof-top width: "<<roof_wid<<endl;
                cout<<"Roof-top area: "<<roof_area<<endl;
                found=true;
            }
            
        }
        if(found==false)
        {
            cout<<"RECORD NOT FOUND!!"<<endl;
        }
    }
    
};
int area_details::area_id=101;

int main()
{
    
    int option;
    do{
        area_details area_obj;
        cout<<"\n==========RAINWATER HARVESTING MANAGEMENT============"<<endl;
        cout<<"1.Building Registration"<<endl<<"2.Rainfall Records"<<endl<<"3.Rainwater Usage Info"<<endl<<"4.Storage Tank Details"<<endl<<"5.Maintanence Amount"<<endl<<"6.Overall Performance Report"<<endl<<"7.Exit"<<endl;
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
                cout<<"Enter the action: "<<endl<<"1.User registration\n2.Search building by ID\n3.Display area details";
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
                case 2:
                int use_op;
                cout<<"Enter whether 1.User 2.Admin ";
                cin>>use_op;
                if(use_op==1)
                {
                    cout<<"User has no access!!";
                }
                
                break;
            }
        }
    }while(option>=1 && option<7);
    return  0;
}
