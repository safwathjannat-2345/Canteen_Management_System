#include<iostream>
#include<array>
#include<algorithm>
#include<utility>
#include<iomanip>
#include<conio.h>
#include<cstring>
using namespace std;

class Member{
protected:
static int totalMember;
string Name;
double Balance;
public:

Member(){
    Name="";
    Balance=0.0;
}

Member(string Name,double Balance){
this->Name=Name;
this->Balance=Balance;
totalMember++;
}

static int totalMembers(){
    return totalMember;
}

virtual double getDiscount()=0;
virtual double getBalance()=0;

virtual double Reacharge(double Tk){
    cout<<endl<<Name<<" Added Tk ="<<Tk<<endl<<"New Balance is : "<<Balance+Tk;
    Balance=Balance+Tk;
    return Balance;
}

virtual void payBill(double Bill){
    double FinalBill=Bill-Bill*getDiscount();
    if(Balance>=FinalBill){
    cout<<endl<<"Discount ="<<getDiscount()*Bill;
    cout<<endl<<"Final Amount ="<<FinalBill;
    cout<<endl<<"Remaining Balance ="<<Balance-FinalBill;
    Balance=Balance-FinalBill;
}
    else{
        cout<<endl<<"Final amount ="<<FinalBill;
        cout<<endl<<"[!] Insufficient Balance . Order Cancelled.";

    }}
};


int Member::totalMember=0;


class HostelMember:public Member{
public:
HostelMember(){};
HostelMember(string name,double balance):Member(name,balance){
this->Name=name;
this->Balance=balance;
}

double getDiscount(){
    return 0.10;
}

double getBalance(){
    return Balance;
}


};


class GuestMember:public Member{
public:
GuestMember(){};
GuestMember(string name,double balance):Member(name,balance){
}

double getDiscount(){
    return 0.0;
}

double getBalance(){
    return Balance;
}};



int main(){

array<pair<string,double>,4>Menu{
      make_pair("Rice",55.00),
      make_pair("Fish",110.00),
      make_pair("Chicken",80.00),
      make_pair("Egg",35.50)

};

cout<<endl<<"\n\n\n******Dining menu******"<<endl;

cout<<endl<<left<<setw(15)<<"Item"<<right<<setw(10)<<"Price"<<endl;

for(pair<string,double>p :Menu){
cout<<endl<<left<<setw(15)<<p.first<<left<<setw(5)<<"--->"<<left<<setw(10)<<fixed<<setprecision(2)<<p.second;
}
cout<<endl;


array<int,4>quan={0,0,0,0};
array<double,4>sub={0,0,0,0};

int choice,quantity,w,y;
double subtotal=0.0,b,s,amount;
int p,q,y2,y3;
string n;

HostelMember k1;
GuestMember k2;
for(;;){
cout<<endl<<"\n******Select here :******\n";
cout<<endl<<"1.Submit Order"<<endl<<"2.See Your Balance"<<endl<<"3.Create Accout"<<endl<<"4.Recharge Your account"<<endl<<"5.Exit"<<endl;
cout<<endl<<"Enter here :";
cin>>q;
if(q==5){
    return 0;
}
switch(q){
case 1:{
cout<<endl<<"\n\n\n******Submit Your order******"<<endl;
cout<<endl<<"Press 1 to Add a Item or 0 to stop :";
cin>>p;

while(p){
cout<<endl<<"Enter Item Number :";
cin>>choice;
try{
    if(choice<1 || choice >4){
        throw "Invalid Input !Enter Again :";
    }

}
catch(const char *msg){
 cout<<endl<<msg;
 cin>>choice;
}
cout<<endl<<"Enter Quantity :";
cin>>quantity;
try{
    if(quantity<=0){
        throw "Invalid Input !Enter Again :";
    }
}
catch(const char *msg){
    cout<<endl<<msg;
    cin>>quantity;
}
quan[choice-1]=quan[choice-1]+quantity;


subtotal=subtotal+(Menu[choice-1].second)*quantity;
sub[choice-1]=Menu[choice-1].second*quan[choice-1];
cout<<endl<<"Press 1 to Add a Item or 0 to stop :";
cin>>p;
}

cout<<endl<<endl<<"Press Any Key to continue...";
_getch();

cout<<endl<<"\n\n\n******Your Order Summery******"<<endl<<endl;
cout<<endl<<"1.Hostel member"<<endl<<"2.Guest Member";
cout<<"\n\nEnter here :";
            cin>>y;
            if(y==1){
            for(int i=0;i<4;i++){
                if(quan[i]>0){
            cout<<endl<<Menu[i].first<<" x "<<quan[i]<<" = "<<sub[i];
                }}
            cout<<endl;
            cout<<endl<<"Subtotal ="<<subtotal;

            k1.payBill(subtotal);

            subtotal=0.0;
            quan.fill(0);
            sub.fill(0);




 }
 if(y==2){
                
                for(int i=0;i<4;i++){
                    if(quan[i]>0){
                        cout<<endl<<Menu[i].first<<" x"<<quan[i]<<" = "<<sub[i];

                    }
                    
                }
                cout<<endl;
                cout<<endl<<"Subtotal ="<<subtotal;
                k2.payBill(subtotal);
                }
}break;
case 2:{
    cout<<endl<<"1.Hostel Member"<<endl<<"2.Guest Member"<<endl<<"Enter Here :";
    cin>>y2;
    if(y2==1){
        cout<<endl<<"Your Current Balanace is :"<<k1.getBalance();
    }
    if(y2==2){
        cout<<endl<<"Your Current Balanace is :"<<k2.getBalance();
    }
    }
break;

case 3:{cout<<endl<<"1.Hostel Member"<<endl<<"2.Guest Member";
            cout<<"\nEnter here :";
            cin>>w;
            if(w==1){
                cout<<"\nEnter Name :";
                cin.ignore();
                getline(cin,n);
                cout<<"\nEnter Balance(in double) :";
                cin>>b;
                k1=HostelMember(n,b);
            }
            if(w==2){
                cout<<"\nEnter Name :";
                cin.ignore();
                getline(cin,n);
                cout<<"\nEnter Balance(in double) :";
                cin>>b;
                k2=GuestMember(n,b);
            }
    
    }break;
case 4:
cout<<endl<<"1.Hostel member"<<endl<<"2.Guest Member";
            cout<<"\nEnter here :";
            cin>>y3;
            if(y3==1){
                cout<<endl<<"Enter amount :";
                cin>>amount;
                k1.Reacharge(amount);
            }
            if(y3==2){
                cout<<endl<<"Enter amount :";
                cin>>amount;
                k2.Reacharge(amount);
            }
}}
return 0;
}