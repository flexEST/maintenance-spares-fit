#include <algorithm>
#include <charconv>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;
struct Job { string id; int priority; map<string,int> needs; };
bool id_ok(const string&s){return !s.empty()&&s.size()<=40&&s.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_")==string::npos;}
int number(const string&s,int lo){int v=0;auto r=from_chars(s.data(),s.data()+s.size(),v);if(r.ec!=errc{}||r.ptr!=s.data()+s.size()||v<lo||v>1000000)throw runtime_error("invalid integer: "+s);return v;}
int main(int argc,char**argv){
 try{
 if(argc!=2)throw runtime_error("usage: maintenance-spares-fit FILE");
 ifstream in(argv[1]);if(!in)throw runtime_error("cannot open file");
 map<string,int> stock; map<string,Job> input; int rows=0;
 for(string line;getline(in,line);){
  istringstream row(line);string type,id,val;
  if(!(row>>type)||type.front()=='#')continue;
  if(++rows>40||!(row>>id>>val)||!id_ok(id))throw runtime_error("invalid record or row limit exceeded");
  if(type=="stock"){
   string extra;
   if(stock.size()==20||(row>>extra)||!stock.emplace(id,number(val,0)).second)throw runtime_error("invalid or duplicate stock: "+id);
  }else if(type=="job"){
   if(input.size()==20)throw runtime_error("at most 20 jobs");
   Job j{id,number(val,1),{}};
   for(string need;row>>need;){auto p=need.find('='); if(p==string::npos||!id_ok(need.substr(0,p))||!j.needs.emplace(need.substr(0,p),number(need.substr(p+1),1)).second)throw runtime_error("invalid or repeated part for "+id); }
   if(j.needs.empty()||!input.emplace(id,j).second)throw runtime_error("empty or duplicate job: "+id);
  }else throw runtime_error("unknown record: "+type);
 }
 if(in.bad()||!in.eof())throw runtime_error("cannot read file");
 if(input.empty())throw runtime_error("no jobs");
 vector<Job> jobs;
 for(auto& [id,j]:input){for(auto& p:j.needs)if(!stock.count(p.first))throw runtime_error("undeclared part: "+p.first);jobs.push_back(j);}
 int n=static_cast<int>(jobs.size());vector<int> suffix(n+1);
 for(int i=n-1;i>=0;--i)suffix[i]=suffix[i+1]+jobs[i].priority;
 int best=-1;vector<string> chosen,answer; auto remaining=stock;
 auto visit=[&](auto& self,int i,int score)->void{
  if(score+suffix[i]<best)return;
  if(i==n){
   if(score>best||(score==best&&(chosen.size()>answer.size()||(chosen.size()==answer.size()&&chosen<answer)))){best=score;answer=chosen;}
   return;
  }
  const auto&j=jobs[i];bool fits=true;
  for(auto& [part,qty]:j.needs)if(remaining.at(part)<qty){fits=false;break;}
  if(fits){
   for(auto& [part,qty]:j.needs)remaining.at(part)-=qty;
   chosen.push_back(j.id);self(self,i+1,score+j.priority);chosen.pop_back();
   for(auto& [part,qty]:j.needs)remaining.at(part)+=qty;
  }
  self(self,i+1,score);
 };
 visit(visit,0,0);
 for(auto& id:answer)for(auto& [part,qty]:input.at(id).needs)remaining.at(part)-=qty;
 for(const auto&j:jobs){
  if(binary_search(answer.begin(),answer.end(),j.id)){cout<<"SELECT "<<j.id<<" priority="<<j.priority<<'\n';continue;}
  bool original=true;for(auto& [part,qty]:j.needs)if(stock.at(part)<qty)original=false;
  cout<<"DEFER "<<j.id<<" reason="<<(original?"allocated_elsewhere":"initial_stock_shortfall")<<" missing=";
  bool first=true;for(auto& [part,qty]:j.needs)if(qty>remaining.at(part)){if(!first)cout<<',';first=false;cout<<part<<':'<<qty-remaining.at(part);}
  cout<<'\n';
 }
 for(auto& [part,qty]:remaining)cout<<"LEFT "<<part<<'='<<qty<<'\n';
 cout<<"TOTAL priority="<<best<<" selected="<<answer.size()<<" deferred="<<jobs.size()-answer.size()<<'\n';
 return answer.size()==jobs.size()?0:1;
 }catch(const exception&e){cerr<<"error: "<<e.what()<<'\n';return 2;}
}
