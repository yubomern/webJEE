import { Component,Input ,Output,EventEmitter} from '@angular/core';
import { Item } from '../Item';

@Component({
  selector: 'app-item',
  imports: [],
  templateUrl: './item.component.html',
  styleUrl: './item.component.css'
})
export class ItemComponent {

  editable = false ;
  @Input() item! : Item;
  @Output() remove  = new EventEmitter<Item>();

  saveItem  (description : string) {
         if(!description) return ;


         this.editable = true ; 
         this.item.description = description;
  }

}
