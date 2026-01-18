<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<!--系统默认模板-->
<HTML>
<HEAD>
<TITLE>测速测试</TITLE>
<META http-equiv=pragma content=no-cache>
<META http-equiv=cache-control content="no-cache, must-revalidate">
<META http-equiv=content-type content="text/html; charset=utf-8">
<META http-equiv=content-script-type content=text/javascript>
<!--系统公共css-->
<STYLE type=text/css>
<%addHttpstyle();%>
</STYLE>
<!--系统公共脚本-->
<SCRIPT language="javascript" src="../common.js"></SCRIPT>
<style>
body {
    background: #292929;
    color: #fff;
}
</style>
<SCRIPT language="javascript" type="text/javascript">
var cgi = new Object();
/********************************************************************
**          on document load
********************************************************************/
function TestModeSelect(){
	if(document.getElementById("testMode").value == 'downloadMode')
	{
		document.getElementById("downloadURL").disabled = false;
		document.getElementById("testURL").disabled = true;
		document.getElementById("reportURL").disabled = true;
	}else{
		document.getElementById("downloadURL").disabled = true;
		document.getElementById("testURL").disabled = false;
		document.getElementById("reportURL").disabled = false;	
	} 
}

function on_init()
{
	TestModeSelect();
	//if(document.getElementById("testMode").value == 'downloadMode')
	//	setTimeout('window.location.reload(true);', 8000);
	sji_docinit(document, cgi);
}

function on_submit() 
{
	with ( document.forms[0] ) 
	{
		postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
		submit();
	}
}

</SCRIPT>
</HEAD>

<!-------------------------------------------------------------------------------------->
<!--主页代码-->
<body topmargin="0" leftmargin="0" marginwidth="0" marginheight="0" alink="#000000" link="#000000" vlink="#000000" onLoad="on_init();" class="bd_style">
	<blockquote>
	<DIV align="left" style="padding-left:20px; padding-top:5px">
	<form id="form" action=/boaform/admin/formSpeedtest method=POST name="speedtestresult">
			<b>测速设置</b>
			<table border="0" cellpadding="0" cellspacing="0" width="500" class="td_set">
			<tr>
				<td width="200px">测速模式:</td>
				<td><select id="testMode" name="testMode" onChange="TestModeSelect()"> <% checkWrite("testMode"); %></select></td>
			</tr>	
			<tr>
				<td>downloadURL:</td>
				<td><input id="downloadURL"  name="downloadURL" size="16" maxlength="256" type="text" style="width:140px" value="<% getInfo("downloadURL"); %>"></td>
			</tr>
			<tr>
				<td>testURL:</td>
				<td><input id="testURL"  name="testURL" size="16" maxlength="256" type="text" style="width:140px" value="<% getInfo("testURL"); %>"></td>
			</tr>
			<tr>
				<td>reportURL:</td>
				<td><input id="reportURL"  name="reportURL" size="16" maxlength="256" type="text" style="width:140px" value="<% getInfo("reportURL"); %>"></td>
			</tr>
			<tr>
				<td>Eupppoename:</td>
				<td><input name="Eupppoename" size="16" maxlength="256" type="text" style="width:140px" value="<% getInfo("Eupppoename"); %>"></td>
			</tr>
			<tr>
				<td>Eupassword:</td>
				<td><input name="Eupassword" size="16" maxlength="256" type="text" style="width:140px" value="<% getInfo("Eupassword"); %>"></td>
			</tr>
			<tr>
				<td>WANInterface:</td>
				<td><select name="waninf"><% checkWrite("WANInterface"); %></select></td>
			</tr>
			<tr>
			<tr>
			<td width="200px"><input type="button" class="btnsaveup" name="btnStart" value="Start" onClick="on_submit()"></td>
			</tr>
			</table>
			<br><br>
			<% dumpSpeedtestInfo(); %>
			<input type="hidden" name="postSecurityFlag" value="">
			</form>
		</DIV>
	</blockquote>	
</body>
<%addHttpNoCache();%>
</html>
