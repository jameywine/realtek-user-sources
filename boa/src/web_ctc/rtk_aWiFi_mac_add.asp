<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<!--系統默認模板-->
<HTML>
<HEAD>
<TITLE>aWiFi設置</TITLE>
<META http-equiv=pragma content=no-cache>
<META http-equiv=cache-control content="no-cache, must-revalidate">
<META http-equiv=content-type content="text/html; charset=utf-8">
<META http-equiv=content-script-type content=text/javascript>
<!--系統公共css-->
<STYLE type=text/css>
@import url(/style/default.css);
</STYLE>
<!--系統公共腳本-->
<SCRIPT language="javascript" src="common.js"></SCRIPT>
<SCRIPT language="javascript" type="text/javascript">
var cgi = new Object();
var rules = new Array();
with(rules){<% rtk_showAWiFiMACTable(); %>}
var mode = sji_queryparam("mode");
var index = mode ? sji_queryparam("index"):-1;
/********************************************************************
**          on document apply
********************************************************************/
function on_init()
{
	sji_docinit(document, cgi);
	if(mode == 1)//edit mode
	{
		form.name.value = rules[index].name;	
		form.mac.value = rules[index].mac;
	}
}

// 檢查字符串，只能包含數字，字符及下劃線
function checkstr(str)
{
	var ch="";
	if(typeof str != "string") return 0;
	for(var i =0;i< str.length; i++) {
		ch = str.charAt(i);
		if(!(ch =="_"||(ch<="9"&&ch>="0")||(ch<="z"&&ch>="a")||(ch<="Z"&&ch>="A"))) return 0;
	}
	return 1;
}
function btnApply()
{
	if(mode == 1)
	{
		form.action.value = "up";
		form.index.value = index;
	}
	else
	{
		form.action.value = "ad";
	}
	if(form.mac.value == "")
	{
		alert("mac 地址不能為空！");
		return false;
	}
	if(!sji_checkmac(form.mac.value))
	{
		alert("mac 地址錯誤！");
		return false;
	}
	if(form.name.value == ""||!checkstr(form.name.value))
	{
		alert("局域網設備名不符！只能包含數字，字符及下劃線！");
		return false;
	}
	for(var i = 0; i < rules.length; i++)
	{
		if((rules[i].mac == form.mac.value)&&(mode!=1 || index!=i))
		{
			alert( "MAC地址已存在");//alert("That rule already exists");
			return false;
		}
	}
	for(var i = 0; i < rules.length; i++)
	{
		if((rules[i].name == form.name.value)&&(mode!=1 || index!=i))
		{
			alert( "局域網設備名已存在");//alert("That rule already exists");
			return false;
		}
	}
	//alert( "POST");//alert("That rule already exists");
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	form.submit();
}
</SCRIPT>
</HEAD>
<!-------------------------------------------------------------------------------------->
<!--主頁代碼-->
<body topmargin="0" leftmargin="0" marginwidth="0" marginheight="0" alink="#000000" link="#000000" vlink="#000000" onLoad="on_init();">
  <blockquote>
	<div align="left" style="padding-left:20px; padding-top:5px">
		<form action=/boaform/admin/rtk_formAWiFiMAC method=POST name="form">
			<b>添加MAC 白名單規則</b><br><br>
			<hr align="left" class="sep" size="1" width="90%">
			<table id="table" border="0" cellpadding="0" cellspacing="0">
			</table>
			<table border="0" cellpadding="0" cellspacing="0">
				<tr>
					<td width="100">局域網設備名&nbsp;</td>
					<td><input type="text" name="name" size="18" maxlength="31"></td>
				</tr>
				<tr>
					<td width="100">MAC地址&nbsp;</td>
					<td><input type="text" name="mac" size="18" maxlength="17"></td>
					<td>(xx-xx-xx-xx-xx-xx)</td>
				</tr>
			</table>
			<hr align="left" class="sep" size="1" width="90%">
			<input type="button" class="button" value="保存/應用" onClick="btnApply()">
			<input type="hidden" name="action" value="ad">
			<input type="hidden" name="index" value="0">
			<input type="hidden" name="submit-url" value="/rtk_aWiFi_macList.asp">
			<input type="hidden" name="postSecurityFlag" value="">
		</form>
	</div>
  </blockquote>
</body>
<%addHttpNoCache();%>
</html>
