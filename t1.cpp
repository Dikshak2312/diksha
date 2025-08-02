#include <iostream>
#include <string>

using namespace std;

struct node{
  string tk_name;
  int priority;
  int t_time;
  node *next;
};

class task{
 node *head;
 node *tail;
 int freq[10] = {0};
 int totalTask ;
 int  totalTime;
 public: 
  task (){
    head =NULL;
    tail = NULL;
  }

  void display(){
    if (!head) {
      cout<<"no task assigned"<<endl;
      return ;
    }
    
    node *p = head;
    cout<<"Priority"<<"\t"<<"Task"<<"\t"<<"time"<<"\t"<<endl;
    while(p){
      cout<<p->priority<<"\t";
      cout<<p->tk_name<<"\t";
      cout<<p->t_time<<"\t";
        cout<<endl;
      p=p->next;
    }
    
    return;
  }
  
void addTask(string t_name, int pr,  int time){
 node *nn = new node;
 if(!nn) return;

 nn->priority = pr;
 nn->tk_name = t_name;
 nn->t_time = time;
 nn->next = NULL;


if(!head){
  head =nn;
  tail = nn;
  return ;
}

if(pr == 1){
  tail->next = nn;
  tail = nn;
  return;
  
}

if(pr == 5){
  nn->next = head;
  head = nn;
  return;
}

node *p = head;
node *prev = NULL;

while(p && p->priority >= pr){
  prev = p;
  p = p->next;
  
}

if(prev){ 
 prev -> next = nn;
 nn->next = p;
}
else {
        // Insert at front if all nodes have lower priority
        nn->next = head;
        head = nn;
    }

    // Update tail if inserted at the end
    if (!nn->next) {
        tail = nn;
    }



return ;
}

void count(){
  
   if(!head){
    cout<<"list is empty\n";
    return;
   }

   node *temp = head;

  while(temp){
    if(temp->priority >= 1 && temp ->priority <= 5)
    freq[temp->priority - 1]++ ;

    temp = temp ->next;
  }
    
   for(int i=0; i<5; i++){
      cout<<freq[i]<<endl;
   }

  return ;
}

void total(){

  totalTask = 0;
  totalTime = 0;
  if(!head){
    cout<<"list is empty\n";
    return ;
  }

  node *temp = head;

  while(temp){
    totalTask++ ;
    totalTime = totalTime + temp->t_time;
    temp = temp->next;
  }

  cout<<"Total tasks:\t"<<totalTask<<endl;
  cout<<"Total time:\t"<<totalTime<<endl;
  return ;

}

void update(string name){

  if(!head){
    cout<<"list is empty";
    return ;
  }
  
  node *p = head;
  while(p && p->tk_name != name){
      p = p->next;
    }

    if(!p){
      cout<<"Task not found\n";
      return;
    }

    cout<<"Enter the updated task name:\n";
    cin>>p->tk_name;
    cout<<"Enter the new priority\n";
    cin>> p->priority;
    cout<<"Enter the updated time\n";
    cin>> p->t_time;
    
    return;
  }



void remove(string name){
  node *p = head;
  node *prev = NULL;
  
  while(p && name != p->tk_name){
      prev = p;
      p = p->next;
    }
    
    
      if(!prev) {
       head = p-> next;
     }

      else  prev->next = p->next;
     
      delete p;
      
  return;
}

void search(string name ){
   if(!head) return;

   node *p = head;

   while(p){
    if(name == p->tk_name){
      cout<<"searched task: "<<endl;
      cout<<"Task: "<<p->tk_name<<"priority: "<<p->priority<<"time: "<<p->t_time<<endl;
      return;
    }

     p = p->next;


   }
 
   cout<<"Task not found"<<endl;

   return;

}



void minTimeRemove(int pr){
  if(!head){
    cout<<"list is empty"<<endl;
    return;
  }

  node *p = head;
  node *prev = NULL;
  node *temp = NULL;
  node *temp_p = NULL;

  while(p){
    if(p->priority == pr){

      if(!temp || p->t_time < temp->t_time){
        temp = p;
        temp_p = prev;
      }

    }
     prev = p;
      p = p->next;
  }

    if(!temp){
      cout<<"No task found of given priority"<<endl;
      return;
    }
    
    if(temp == head){
      head = temp->next;

    }
    else{
       temp_p->next = temp->next;

    }
    

    delete temp;

    cout<<"deleted task "<<endl;
  
    return ;
}


};





int main(){
  task my_list;
  
  int choice;
 
  
  while(true){
    
    cout<<"\n---Task manager menu-----\n";
    cout<<"1.Add task\n";
    cout<<"2.Display task\n";
    cout<<"3.Remove  the task\n";
    cout<<"4.Search the task\n";
    cout<<"5.Minimum time task remove\n";
    cout<<"6.Updating the task\n";
    cout<<"7.Display priority count\n";
    cout<<"8.Total task and total time\n";
    cout<<"9.Exit\n";
    cout<<"enter your choice: "<<endl;
    cin>>choice;//Clear newline from previous input
    
    
    switch (choice){
       case 1:{
          int pr;
          int time;
          string name;
         
          my_list.addTask("w1", 4, time);
          my_list.addTask("w2", 4, time);
          my_list.addTask("w3", 4, time);
          my_list.addTask("w4", 3, time);
          my_list.addTask("w5", 3, time);
          my_list.addTask("w6", 3, time);
          my_list.addTask("w67", 5, time);
          my_list.addTask("w45", 2, time);
          my_list.addTask("work1", 2, time);
          my_list.addTask("work3", 5, time);
          my_list.addTask("work5", 1, time);
          my_list.addTask("work6", 1, time);
         
         break;
         
       }
       
       case 2:
         cout<<"Displaying the task menu: \n";
         my_list.display();
         break;
         
       case 3:{
          string name;
          cout<<"Enter the task to be remove\n";
           cin>>name;
          my_list.remove(name);
          break;
       }
        

        case 4:{
          string name;
          cout<<"Enter task to be searched:\n";
          cin>>name;
          my_list.search(name);
          break;
        }

        case 5:{
          int pr;
          cout<<"enter the priority of the task:"<<endl;
          cin>>pr;
          my_list.minTimeRemove(pr);
          break;
        }

        case 6:{
          string name;
          cout<<"Enter the name of task to be updated: \n";
          cin>>name;
          my_list.update(name);
          break;
        }

        case 7:{
          cout<<"displayiing the frequency of task:"<<endl;
          my_list.count();
          break;
        }

        case 8:
         my_list.total();
         break;

        case 9:
        cout<<"Exiting the program\n";
        return 0;  
       
       default:
         cout<<"enter the valid choice\n";
    
  }
    
  
    
  }
  
  
return 0;
}
