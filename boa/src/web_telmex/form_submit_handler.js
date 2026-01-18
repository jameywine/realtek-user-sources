window.parent.dispatchEvent(window.parent.endLoadingEvent);
var forms = document.getElementsByTagName("form")
 //|| this.elements[7].id === 'undefined' || this.elements[7].id!= "syslog_submit"
for(var i = 0; i<forms.length; i++){
  forms[i].addEventListener("submit", function(event)
  {
    if((this.elements === undefined || this.elements[0] === undefined || this.elements[0].id === undefined || this.elements[0].id!= "backup_submit") && (this.elements === undefined || this.elements[8] === undefined || this.elements[8].id === undefined || this.elements[8].id!= "syslog_submit")){
     if(!event.defaultPrevented)
      window.parent.dispatchEvent(window.parent.startLoadingEvent);
   }
  });
}