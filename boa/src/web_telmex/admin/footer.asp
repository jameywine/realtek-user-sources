<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.01 Transitional//EN">
<html>
<head>
<meta http-equiv="Content-Type" content="text/html" charset="utf-8">
<script type="text/javascript" src="/cookie.js"></script>
<script>
function aliveCall(){
var xhttp = new XMLHttpRequest();
var href_home = window.parent.parent.location.href.indexOf("login.asp") == -1;
var href_sub_home = window.parent.location.href.indexOf("login.asp") == -1;
 if (href_home && href_sub_home) {
  xhttp.open("GET", "/boaform/ConnectedUser");
  xhttp.onreadystatechange = function() {
   if (this.readyState == 4 && this.response == "TIMEDOUT") {
    window.parent.parent.location.replace("/admin/login.asp");
    clearInterval(call);
   }
  };
   xhttp.send();
  }
}
var call = setInterval(aliveCall, 2000);
</script>
<body>
 <font size="2" face="arial" color="gray"><center>
 Copyright 2017 All right reserved. Privacy Policy. </center></font>
</body>
</html>
