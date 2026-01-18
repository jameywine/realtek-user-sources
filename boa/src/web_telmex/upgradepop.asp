<!DOCTYPE html>
<html>
<head>
<meta http-equiv="Content-Type" content="text/html" charset="utf-8">
<title><% multilang_old("UPGRADE POPUP"); %></title>
<link rel="stylesheet" href="admin/content.css">
<link rel="stylesheet" href="admin/style.css">
<link href="graphics/favicon.ico" type="image/x-icon" rel="shortcut icon" />
<style>
 #cntdwn{ border-color: white;border-width: 0px;font-size: 12pt;color: red;text-align:center; font-weight:bold; font-family: Courier;}
body
{
background-color:white;
}
</style>
<script language=javascript>
var h;
var init=0;
var bar = 0;
var line = "|";
var amount ="|";
var timeInterval = 0;

function count()
{
	bar= bar+1;
	amount =amount + line;
	document.frm.chart.value=amount;
	document.frm.percent.value=bar+"%";
	if(timeInterval == 0)
	{
		timeInterval =  10*h;
	}
	if (bar<99)
	{
		setTimeout("count()",timeInterval);
	}
	
	if (bar <= 20) 
	{
		frm.textname.value='Firmware upgrading, Please wait ...';  
	}
	if (bar > 20 && bar < 99) { 
		frm.textname.value='System restarting, Please wait ...'; 
	}
	if (bar >= 99) 
	{ 
	 	top.location.href="/admin/login.asp" ;
	}
}

function load()
{
	for( i=0; i< init; i++)
	{
		bar= bar+1;
		amount =amount + line;
	}		
	document.frm.chart.value=amount;
	document.frm.percent.value=bar+"%";	
}
</script>
 </head>
 <body onLoad="load();" align="center">
 <div class="upgp">
 <form action=/boaform/formStopUpload method=post name="frm">
 	<b>
 	<BR><BR>
 	<input style="color:red; font-weight:bold; border:none;" type="text" name="textname" size=40 id="cntdwn">
 	</b>
	<BR>
	<BR>
 	<input style="color:red; font-weight:bold; font-family:Arial; text-align:left; border:none;" type=text name=chart size=50 id="cntdwn">
	<BR>
	<input style="color:red; font-weight:bold; font-family:Arial; text-align:center; border:none;" type=text name=percent size=50 id="cntdwn">
 	<script>
 	<% upgpinit(); %>
	count();
 	</script>
 </form>
 <BR>
 <h4>Please note do NOT power off the device during the upload because it may crash the system.</h4>
 </div>
 </body>
 </html>