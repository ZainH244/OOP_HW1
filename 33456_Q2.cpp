#include<iostream>
#include<vector>
#include<string>
#include<unordered_map>
#include<queue>
using namespace std;
class sensorreading{
    private:
    int sensorid;
    string location;
    string sensortype;
    double value;
    public:
    sensorreading():sensorid(0),location(""),sensortype(""),value(0.0){}
    sensorreading(int id,string loc,string type,double val):sensorid(id),location(loc),sensortype(type),value(val){}
    int getid()const{return sensorid;}
    string getlocation()const{return location;}
    string gettype()const{return sensortype;}
    double getvalue()const{return value;}
};
class alert{
    private:
    int priority;
    string message;
    string alerttype;
    public:
    alert(int p,string m,string t):priority(p),message(m),alerttype(t){}
    int getpriority()const{return priority;}
    string getmessage()const{return message;}
    string gettype()const{return alerttype;}
    bool operator<(const alert& other)const{
        return priority<other.priority;
    }
};
class sensorprocessor{
    private:
    unordered_map<int,sensorreading> idmap;
    unordered_map<string,vector<sensorreading>> locmap;
    priority_queue<alert> alertq;
    public:
    void addsensorreading(const sensorreading& reading){
        idmap[reading.getid()]=reading;
        locmap[reading.getlocation()].push_back(reading);
    }
    void addalert(const alert& alrt){
        alertq.push(alrt);
    }
    void processnextalert(){
        if(alertq.empty()){
            cout<<"no alerts to process"<<endl;
            return;
        }
        alert top=alertq.top();
        cout<<"processing: ["<<top.gettype()<<"] "<<top.getmessage()<<" (priority: "<<top.getpriority()<<")"<<endl;
        alertq.pop();
    }
    sensorreading* findsensorbyid(int id){
        if(idmap.find(id)==idmap.end())
			return nullptr;
        return &idmap[id];
    }
    vector<sensorreading> getsensorsbylocation(const string& loc){
        if(locmap.find(loc)==locmap.end())
			return vector<sensorreading>();
        return locmap[loc];
    }
};
int main(){
    sensorprocessor sp;
    sensorreading s1(101,"building_a","temperature",22.5);
    sensorreading s2(102,"building_a","humidity",45.0);
    sp.addsensorreading(s1);
    sp.addsensorreading(s2);
    alert a1(10,"fire detected","critical");
    alert a2(2,"maintenance required","info");
    sp.addalert(a2);
    sp.addalert(a1);
    sp.processnextalert();
    sensorreading* res=sp.findsensorbyid(101);
    if(res)cout<<"id: "<<res->getid()<<" at "<<res->getlocation()<<endl;
    vector<sensorreading> locres=sp.getsensorsbylocation("building_a");
    cout<<"sensors in building_a: "<<locres.size()<<endl;
    return 0;
}