#include<iostream>
#include<vector>
#include<string>
using namespace std;
class area_details
{
    int area_id;
    double roof_area,roof_len,roof_wid;
    string roof_type;
    public:
    void get_areadet()
    {
        cout<<"=========Buliding Area Registratiion============"<<endl;
        cout<<"Enter the length of your buliding roof(in m): ";
        cin>>roof_len;
        cout<<"\nEnter the width of the roof top(in m): ";
        cin>>roof_wid;
        cout<<"\nEnter thr roof type whether Concrete or Tile: ";
        cin>>roof_type;
        roof_area=roof_len*roof_wid;
        cout<<"-->Your ROOF-TOP AREA is "<<roof_area<<" sq.m";
    }
};

int main()
{
    area_details a1;
    int option;
    do{
        cout<<"\n==========RAINWATER HARVESTING MANAGEMENT============"<<endl;
        cout<<"1.Building Registration"<<endl<<"2.Rainfall Records"<<endl<<"3.Rainwater Usage Info"<<endl<<"4.Storage Tank Details"<<endl<<"5.Maintanence Amount"<<endl<<"6.Overall Performance Report"<<endl<<"7.Exit"<<endl;
        cin>>option;
        switch(option)
        {
            case 1:
            int reg_op;
            cout<<"Enter the action: "<<endl<<"1.User registration\n2.Search building by ID\n";
            cin>>reg_op;
            if(reg_op==1)
            {
                a1.get_areadet();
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
            else
            {
                
            }
            break;
        }
        
    }while(option>=1 && option<=7);
    return  0;
}
