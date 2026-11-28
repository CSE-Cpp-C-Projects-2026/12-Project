#include<iotream>
#include<vector>
#include<string>

using namepace std;
class area_details
{
    vector<int>area_id;
    vector<double>roof_area;
    vector<string>roof_type;
    public:
    void get_areadet()
    {
        cout<<"=========Buliding Area Registratiion============"<<endl;
        cout<<"Enter the area of your buliding roof: ";
        cin>>roof_area.push_back();
        cout<<"\nEnter thr roof type whether Concrete or Tile: ";
        getline(cin,roof_type.push_back());
    }
    


};
int main()
{
    int option;
    do{
        cout<<"\n==========RAINWATER HARVESTING MANAGEMENT============"<<endl;
        cout<<"1.Building Registration"<<endl<<"2.Rainfall Records"<<endl<<"3.Rainwater Usage Info"<<"4.Storage Tank Details"<<endl<<"5.Maintanence Amount"<<endl<<"6.Overall Performance Report"<<endl;
        cin>>option;
        switch(option)
        {
            case 1:
            area_details a1;
            
            case 2:
            cout<<"Enter whether 1.User 2.Admin ";
            cin>>use_op;
            if(use_op==1)
            {
                cout<<"User has no access!!"
            }
        }
        
    }
}
