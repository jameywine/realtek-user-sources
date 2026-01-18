var modalLoaded = true;
var confirmCallback;
var cancelCallback;
/** Modal elements creation **/
var alertContentElement = document.createElement("p");
var alertContentElementText = document.createTextNode("Some text in the Modal..")
alertContentElement.setAttribute("class", "modal-text");
alertContentElement.appendChild(alertContentElementText);
var alertModalContent = document.createElement("div");
alertModalContent.setAttribute("class", "modal-content")
var confirmBtn = document.createElement("button")
confirmBtn.appendChild(document.createTextNode("Ok"));
confirmBtn.setAttribute("class", "confirm-btn")
var cancelBtn = document.createElement("button")
cancelBtn.appendChild(document.createTextNode("Cancel"));
cancelBtn.setAttribute("class", "cancel-btn")
var okBtn = document.createElement("button")
okBtn.appendChild(document.createTextNode("Ok"));
okBtn.setAttribute("class", "confirm-btn")
var buttonContainer = document.createElement("div")
buttonContainer.setAttribute("class", "button-container")
buttonContainer.appendChild(okBtn);
buttonContainer.appendChild(cancelBtn)
buttonContainer.appendChild(confirmBtn)
alertModalContent.appendChild(alertContentElement);
alertModalContent.appendChild(buttonContainer)
var modal = document.createElement("div")
modal.setAttribute("id", "alertModal")
modal.setAttribute("class", "modal")
modal.style.display = "none";
modal.appendChild(alertModalContent);
document.getElementsByTagName("body")[0].appendChild(modal);
/** end Modal elements creation **/
okBtn.onclick = function() {
    modal.style.display = "none";
}
cancelBtn.onclick = function() {
 if(cancelCallback)
  cancelCallback();
    modal.style.display = "none";
}
confirmBtn.onclick = function() {
 if(confirmCallback)
  confirmCallback();
    modal.style.display = "none";
}
// When the user clicks anywhere outside of the modal, close it
window.onclick = function(event) {
    if (event.target == modal) {
        modal.style.display = "none";
    }
}
window.alert = function(text){
 alertContentElement.innerHTML = text;
 okBtn.style.display = "inline";
 confirmBtn.style.display = "none";
 cancelBtn.style.display = "none";
 modal.style.display = "block";
}
var myconfirm = function(message, confirmCb, cancelCb){
 alertContentElement.innerHTML = message;
 okBtn.style.display = "none";
 confirmBtn.style.display = "inline";
 cancelBtn.style.display = "inline";
 confirmCallback = confirmCb;
 cancelCallback = cancelCb;
 modal.style.display = "block";
}