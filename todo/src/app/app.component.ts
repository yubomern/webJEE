import { Component } from '@angular/core';

@Component({
  selector: 'app-root',
  imports: [],
  templateUrl: './app.component.html',
  styleUrl: './app.component.css'
})
export class AppComponent {
  title = 'todo';


  filter: "all" |  "active " | "done" = "all" ;

  allItems  =  [
    {
      description : "eat" ,  done : true ,
      


    },
    { description: "sleep", done: false },
    { description: "play", done: false },
    { description: "laugh", done: false },
  ];
  get items () {
    if(this.filter =="all") {
      return this.allItems;
    }
    return this.allItems.filter(el=>this.filter == "done" ? el.done:!el.done);

  }
  addItem  (description:string) {
    if(!description) return ;
    this.allItems.unshift({
      description ,
      done:false
    });
  }  


}
