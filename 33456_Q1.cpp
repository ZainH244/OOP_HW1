#include<iostream>
#include<string>
using namespace std;

class player{
    private:
    int id;
    string name;
    int level;
    string type;
    int arrivalorder;
    public:
    player():id(-1),name(""),level(0),type(""),arrivalorder(-1){}
    player(int i,string n,int l,string t,int a):id(i),name(n),level(l),type(t),arrivalorder(a){}
    int getid(){
        return id;
    }
    string getname(){
        return name;
    }
    int getlevel(){return level;}
    string gettype(){return type;}
    int getarrivalorder(){return arrivalorder;}
    void setlevel(int l){level=l;}
};
class node{
    public:
    player data;
    node* next;
    node(player p):data(p),next(NULL){}
};
class myqueue{
    node* front;
    node* rear;
    int count;
    public:
    myqueue():front(NULL),rear(NULL),count(0){}
    void push(player p){
        node* temp=new node(p);
        if(!rear){front=rear=temp;}
        else{rear->next=temp;rear=temp;}
        count++;
    }
    player pop(){
        if(!front)return player();
        node* temp=front;
        player p=temp->data;
        front=front->next;
        if(!front)rear=NULL;
        delete temp;
        count--;
        return p;
    }
    void remove(int id){
        node* curr=front;
        node* prev=NULL;
        while(curr){
            if(curr->data.getid()==id){
                if(prev)prev->next=curr->next;
                else front=curr->next;
                if(curr==rear)rear=prev;
                delete curr;
                count--;
                return;
            }
            prev=curr;curr=curr->next;
        }
    }
    int getcount(){return count;}
};

class priorityqueue{
    node* head;
    int count;
    public:
    priorityqueue():head(NULL),count(0){}
    void push(player p){
        node* temp=new node(p);
        if(!head||p.getlevel()>head->data.getlevel()||(p.getlevel()==head->data.getlevel()&&p.getarrivalorder()<head->data.getarrivalorder())){
            temp->next=head;head=temp;
        }
        else{
            node* curr=head;
            while(curr->next&&(curr->next->data.getlevel()>p.getlevel()||(curr->next->data.getlevel()==p.getlevel()&&curr->next->data.getarrivalorder()<p.getarrivalorder()))){
                curr=curr->next;
            }
            temp->next=curr->next;
            curr->next=temp;
        }
        count++;
    }
    player pop(){
        if(!head)return player();
        node* temp=head;
        player p=temp->data;
        head=head->next;
        delete temp;
        count--;
        return p;
    }
    void remove(int id){
        node* curr=head;
        node* prev=NULL;
        while(curr){
            if(curr->data.getid()==id){
                if(prev)prev->next=curr->next;
                else head=curr->next;
                delete curr;
                count--;
                return;
            }
            prev=curr;curr=curr->next;
        }
    }
    player* find(int id){
        node* curr=head;
        while(curr){
            if(curr->data.getid()==id)return &(curr->data);
            curr=curr->next;
        }
        return NULL;
    }
    int getcount(){return count;}
};
class undonode{
    public:
    string type;
    player p;
    int val;
    undonode* next;
    undonode(string t,player pl,int v=0):type(t),p(pl),val(v),next(NULL){}
};

class mystack{
    undonode* top;
    public:
    mystack():top(NULL){}
    void push(string t,player p,int v=0){
        undonode* temp=new undonode(t,p,v);
        temp->next=top;top=temp;
    }
    undonode* pop(){
        if(!top)return NULL;
        undonode* temp=top;
        top=top->next;
        return temp;
    }
};
int main(){
    int q;
    if(!(cin>>q))return 0;
    priorityqueue vipq;
    myqueue normq;
    mystack undos;
    int arrivalcount=0;
    while(q--){
        string cmd;
        cin>>cmd;
        if(cmd=="REGISTER"){
            int id,lvl;string name,type;
            cin>>id>>name>>lvl>>type;
            bool exists=false;
            if(vipq.find(id))exists=true;
            if(!exists){
                player p(id,name,lvl,type,arrivalcount++);
                if(type=="VIP")vipq.push(p);
                else normq.push(p);
                undos.push("REGISTER",p);
            }
        }
        else if(cmd=="PLAY"){
            if(vipq.getcount()>0){
                player p=vipq.pop();
                cout<<p.getid()<<" "<<p.getname()<<endl;
                undos.push("PLAY",p);
            }
            else if(normq.getcount()>0){
                player p=normq.pop();
                cout<<p.getid()<<" "<<p.getname()<<endl;
                undos.push("PLAY",p);
            }
            else{cout<<"NO PLAYERS"<<endl;}
        }
        else if(cmd=="BOOST"){
            int id,x;cin>>id>>x;
            player* p=vipq.find(id);
            if(p){
                undos.push("BOOST",*p,x);
                int newlvl=p->getlevel()+x;
                int oldid=p->getid();
                string oldname=p->getname();
                int oldarrival=p->getarrivalorder();
                string oldtype=p->gettype();
                vipq.remove(id);
                player updated(oldid,oldname,newlvl,oldtype,oldarrival);
                vipq.push(updated);
            }
        }
        else if(cmd=="WITHDRAW"){
            int id;cin>>id;
            player* p=vipq.find(id);
            if(p){undos.push("WITHDRAW",*p);vipq.remove(id);}
        }
        else if(cmd=="STATUS"){
            cout<<vipq.getcount()<<" "<<normq.getcount()<<endl;
        }
        else if(cmd=="UNDO"){
            undonode* u=undos.pop();
            if(u){
                if(u->type=="REGISTER"){
                    if(u->p.gettype()=="VIP")vipq.remove(u->p.getid());
                    else normq.remove(u->p.getid());
                }
                else if(u->type=="PLAY"){
                    if(u->p.gettype()=="VIP")vipq.push(u->p);
                    else normq.push(u->p);
                }
                else if(u->type=="BOOST"){
                    vipq.remove(u->p.getid());
                    vipq.push(u->p);
                }
                else if(u->type=="WITHDRAW"){
                    if(u->p.gettype()=="VIP")vipq.push(u->p);
                    else normq.push(u->p);
                }
                delete u;
            }
        }
    }
    return 0;
}