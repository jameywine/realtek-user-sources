'use strict';

var mjstr = "";
var getCookie = function(cname) {
  var name = cname + "=";
  var decodedCookie = decodeURIComponent(document.cookie);
  var ca = decodedCookie.split(';');
  for(var i = 0; i <ca.length; i++) {
      var c = ca[i];
      while (c.charAt(0) == ' ') {
          c = c.substring(1);
      }
      if (c.indexOf(name) == 0) {
          return c.substring(name.length, c.length);
      }
  }
  return "";
}
/////////////////////////////////////////////updatetabid//////////////////////////////////////
function updatetabid(){
  var Password = {
    _pattern : /[a-zA-Z0-9_\-\+\.]/,
    _getRandomByte : function()
    {
      if(window.crypto && window.crypto.getRandomValues)
      {
        var result = new Uint8Array(1);
        window.crypto.getRandomValues(result);
        return result[0];
      }
      else if(window.msCrypto && window.msCrypto.getRandomValues)
      {
        var result = new Uint8Array(1);
        window.msCrypto.getRandomValues(result);
        return result[0];
      }
      else
      {
        return Math.floor(Math.random() * 256);
      }
    },
    generate : function(length)
    {
      return Array.apply(null, {'length': length})
        .map(function()
        {
          var result;
          while(true)
          {
            result = String.fromCharCode(this._getRandomByte());
            if(this._pattern.test(result))
            {
              return result;
            }
          }
        }, this)
        .join('');
    }
  };
  mjstr = Password.generate(16);
  ///////////////////////////////////////////////////////////////////////////////////////////////
}
function updateCookie(){
  if(document.hidden){
    if(getCookie("sessionid") && sessionStorage.sessionid && getCookie("sessionid") == sessionStorage.sessionid)
      document.cookie="sessionid=;expires=Thu, 01 Jan 1970 00:00:01 GMT;"
  }else{
    if(getCookie("sessionid") != sessionStorage.sessionid)
      document.cookie="sessionid="+sessionStorage.sessionid+";path=/";
  }
  setTimeout(updateCookie, 100);
};
updateCookie();
if(!isLoginPage()){
  updatetabid();
  let sessionid = getCookie("sessionid");
  if(!sessionStorage.sessionid){
    sessionStorage.sessionid = mjstr;
    window.location.replace("/admin/login.asp");
  }else{
    document.cookie="sessionid="+ sessionStorage.sessionid +";path=/"
  }
}
if(isLoginPage()){
  updatetabid();
   if(!sessionStorage.sessionid){
      sessionStorage.sessionid = mjstr;
   }
 //document.cookie="sessionid="+sessionStorage.sessionid+";path=/";
 document.getElementById("tab-input").value=sessionStorage.sessionid;
 /*var logoutReq = new XMLHttpRequest();
.logoutReq.open("POST", "/boaform/admin/formLogout");
.logoutReq.setRequestHeader("Content-type", "application/x-www-form-urlencoded");
.logoutReq.send("save=ok&submit-url=/");*/
}
function isLoginPage(){
  return !(window.location.href.indexOf("/admin/login.asp") == -1);
}
function isFooterPage(){
  return !(window.location.href.indexOf("/admin/footer.asp") == -1);
}
if(!isLoginPage() && !isFooterPage()){
  var loginCheckRequest = new XMLHttpRequest();
  loginCheckRequest.readyState = 0;
  loginCheckRequest.open("GET", "/boaform/isUserConnected", true);
  loginCheckRequest.onreadystatechange = function() {
          if (this.readyState == 4 && this.response != "Done") {
              window.location.replace("/admin/login.asp");
         }
      };
  loginCheckRequest.setRequestHeader("Content-type", "application/x-www-form-urlencoded");
  loginCheckRequest.send("sessionid="+sessionStorage.sessionid);
}
var styleExists = function(currentDoc){
  var ss = currentDoc.styleSheets;
  for(var i = 0; i<ss.length ; i++){
    if(ss[i].href && ss[i].href.indexOf("/style/style.css") >= 0)
      return true
  }
  return false;
}
if(!isLoginPage()){
  var onIframeLoad=function(iframe, index){
    iframe.onload = function(){
      var innerDoc = iframe.contentDocument || iframe.contentWindow.document;
      //if(!styleExists(innerDoc))
      //  return;
      var link = document.createElement("link");
      link.setAttribute("rel", "stylesheet")
      link.setAttribute("href", "/style/modal.css")
      link.setAttribute("type", "text/css")
      innerDoc.getElementsByTagName("head")[0].appendChild(link);
      var script = document.createElement("script");
      script.setAttribute("type", "text/javascript");
      script.setAttribute("src", "/modal.js");
      innerDoc.getElementsByTagName("body")[0].appendChild(script);
      //auto select first submenu
      if(iframe.name == "submenu"){
        innerDoc.getElementsByTagName("span")[0].click()
      }
      if(iframe.name == "view"){
        script = document.createElement("script");
        script.setAttribute("type", "text/javascript");
        script.setAttribute("src", "/form_submit_handler.js");
        innerDoc.getElementsByTagName("body")[0].appendChild(script);
      }
    }
  }
  document.addEventListener('DOMContentLoaded', function(){
    var iframes = document.getElementsByTagName("iframe");
    for(var i=0; i<iframes.length; i++){
      onIframeLoad(iframes[i], i);
    }
  })
}
window.startLoadingEvent = new Event("startLoading");
window.addEventListener("startLoading", function(){
  document.getElementById("loading").style.display = "block";
})
window.endLoadingEvent = new Event("endLoading");
window.addEventListener("endLoading", function(){
  document.getElementById("loading").style.display = "none";
})
setTimeout(function(){
  var loading = document.getElementById("loading");
  if(loading)
    loading.style.height=document.documentElement.clientHeight+"px";
}, 100)
