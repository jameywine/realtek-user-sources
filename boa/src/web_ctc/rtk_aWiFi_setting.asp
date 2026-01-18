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

function on_init(){
	if(<% checkWrite("rtk_aWiFi_enabled"); %> == 1){
		document.formAWiFi.aWiFi_enable[1].checked = true;
		document.formAWiFi.ext_if.disabled = false;

		var ifIdx = <%checkWrite("rtk_awifi-ext-itf"); %>;
		if (ifIdx != 65535)
			document.formAWiFi.ext_if.value = ifIdx;
		else
			document.formAWiFi.ext_if.selectedIndex = 0;
		
			
		if(<% checkWrite("rtk_aWiFi_wlan0_enabled"); %> == 1){
			document.formAWiFi.wlan0_enable[1].checked = true;
		}else
			document.formAWiFi.wlan0_enable[0].checked = true;
		
		if(<% checkWrite("rtk_aWiFi_wlan1_enabled"); %> == 1){
			document.formAWiFi.wlan1_enable[1].checked = true;	
		}else
			document.formAWiFi.wlan1_enable[0].checked = true;
		
	}else{
		document.formAWiFi.aWiFi_enable[0].checked = true;
		document.formAWiFi.ext_if.disabled = true;
		
		document.formAWiFi.wlan0_enable[0].disabled = true;
		document.formAWiFi.wlan0_enable[1].disabled = true;
		document.formAWiFi.wlan1_enable[0].disabled = true;
		document.formAWiFi.wlan1_enable[1].disabled = true;
		
	}		
}


function changeAWiFiCap()
{
	if(document.formAWiFi.aWiFi_enable[0].checked){
		document.formAWiFi.aWiFi_enable.value = "0";
		document.formAWiFi.ext_if.disabled = true;
		
		document.formAWiFi.wlan0_enable[0].disabled = true;
		document.formAWiFi.wlan0_enable[1].disabled = true;
		document.formAWiFi.wlan1_enable[0].disabled = true;
		document.formAWiFi.wlan1_enable[1].disabled = true;
		
	}else{
		document.formAWiFi.aWiFi_enable.value = "1";
		document.formAWiFi.ext_if.disabled = false;
		
		document.formAWiFi.wlan0_enable[0].disabled = false;
		document.formAWiFi.wlan0_enable[1].disabled = false;
		document.formAWiFi.wlan1_enable[0].disabled = false;
		document.formAWiFi.wlan1_enable[1].disabled = false;
		
	}
}

function changeWlanCap(interface, enable)
{
	if(enable == 0){
		if(interface == 0)
			document.formAWiFi.wlan0_enable.value = "0";
		else
			document.formAWiFi.wlan1_enable.value = "0";
	}else{
		if(interface == 0)
			document.formAWiFi.wlan0_enable.value = "1";
		else
			document.formAWiFi.wlan1_enable.value = "1";
	}
}

function on_submit()
{
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	return true;
}

</SCRIPT>
</HEAD>
<body topmargin="0" leftmargin="0" marginwidth="0" marginheight="0" alink="#000000" link="#000000" vlink="#000000" onLoad="on_init();">
	<blockquote>
		<DIV align="left" style="padding-left:20px; padding-top:5px">
			<form action=/boaform/admin/rtk_formAWiFi method=post name="formAWiFi">
				<b>aWiFi設置.</b><br><br>
				<hr align="left" class="sep" size="1" width="90%">
				<table width="538px" border="0" cellspacing="1" cellpadding="3">
					<tr>				
						<td>aWiFi&nbsp;:</td>
						<td><input type="radio" value="0" name="aWiFi_enable" onClick="changeAWiFiCap();"> &nbsp;&nbsp;禁用</td>
						<td><input type="radio" value="1" name="aWiFi_enable" onClick="changeAWiFiCap();"> &nbsp;&nbsp;啟用</td>
					</tr>
					
					<tr>
				  	<td>WAN Interface:&nbsp;</td>
					<td> <select name="ext_if" <%checkWrite("rtk_wifidogd"); %>> <% if_wan_list("rt"); %> </select> </td>
				   </tr>
			  
					
					<tr>				
						<td>WLAN2.4G&nbsp;:</td>
						<td><input type="radio" value="0" name="wlan0_enable" onClick="changeWlanCap(0,0);"> &nbsp;&nbsp;禁用</td>
						<td><input type="radio" value="1" name="wlan0_enable" onClick="changeWlanCap(0,1);"> &nbsp;&nbsp;啟用</td>
					</tr>
					
					<tr>				
						<td>WLAN5G&nbsp;:</td>
						<td><input type="radio" value="0" name="wlan1_enable" onClick="changeWlanCap(1,0);"> &nbsp;&nbsp;禁用</td>
						<td><input type="radio" value="1" name="wlan1_enable" onClick="changeWlanCap(1,1);"> &nbsp;&nbsp;啟用</td>
					</tr>
					
					
				</table>
				<hr align="left" class="sep" size="1" width="90%">
				<input type="submit" class="button" value="確 定" onClick="on_submit()">
				<input type="hidden" name="submit-url" value="/rtk_aWiFi_setting.asp"> 
				<input type="hidden" name="postSecurityFlag" value="">
			</form>
		</div>
</blockquote>
</body>
<%addHttpNoCache();%>
</html>

