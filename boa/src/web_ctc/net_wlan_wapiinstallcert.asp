<%@LANGUAGE="VBSCRIPT" CODEPAGE="65001"%>
<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<!--系统默认模板-->
<HTML>
<HEAD>
<TITLE>WAPI-证书安装</TITLE>
<META http-equiv=pragma content=no-cache>
<META http-equiv=cache-control content="no-cache, must-revalidate">
<META http-equiv=content-type content="text/html; charset=utf-8">
<META http-equiv=content-script-type content=text/javascript>
<!--系統公共css-->
<STYLE type=text/css>
@import url(/style/default.css);
</STYLE>
<!--系統公共腳本-->
<SCRIPT language="javascript" src="urlEncodeGBK.js"></SCRIPT>
<SCRIPT language="javascript" src="common.js"></SCRIPT>
<script type="text/javascript" src="share.js" charset="gbk"></script>
<SCRIPT language="javascript" type="text/javascript">

var wapi_mode = <% checkWrite("WapiMode"); %>;
var CFG80211WapiClientSpport = <% checkWrite("CFG80211WapiClientSpport"); %>;

function sendClicked(F)
{
  if(document.InstallCaCert.ca_binary.value == "" && document.InstallCaCert==F){
  	document.InstallCaCert.ca_binary.focus();
	alert("File name cann't empty.");
	return false;
  }

  if(document.InstallAsuCert.asu_binary.value == "" && document.InstallAsuCert==F){
	document.InstallAsuCert.asu_binary.focus();
	alert("File name cann't empty.");
	return false;
  }

  if(document.InstallUserCert2.user_binary.value == "" && document.InstallUserCert2==F){
	document.InstallUserCert2.user_binary.focus();
	alert("File name cann't empty.");
	return false;
  }

  if(CFG80211WapiClientSpport){
	  if(document.InstallAsueCert.user_binary.value == "" && document.InstallAsueCert==F){
		document.InstallAsueCert.user_binary.focus();
		alert("File name cann't empty.");
		return false;
	  }
  }

  F.submit();
}

function show_two_cert(){
	document.WapiMode.wapimode[0].checked = true;
	document.WapiMode.wapimode.value=0;
	document.getElementById("show_InstallAsuCert").style.display = "none";
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	document.forms[0].submit();
}

function show_three_cert(){
	document.WapiMode.wapimode[1].checked = true;
	document.WapiMode.wapimode.value=1;
	document.getElementById("show_InstallAsuCert").style.display = "";
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	document.forms[0].submit();
}

function on_init(){
	if(CFG80211WapiClientSpport){
		document.getElementById("show_InstallAsueCert").style.display = "";
	}else{
		document.getElementById("show_InstallAsueCert").style.display = "none";
	}

 	if(wapi_mode == 2){
		document.WapiMode.wapimode[0].checked = true;
		document.WapiMode.wapimode[1].checked = false;
		document.getElementById("show_InstallAsuCert").style.display = "none";
	}
	if(wapi_mode == 3){
		document.WapiMode.wapimode[0].checked = false;
		document.WapiMode.wapimode[1].checked = true;
		document.getElementById("show_InstallAsuCert").style.display = "";
	}
}

</script>
</head>

<body topmargin="0" leftmargin="0" marginwidth="0" marginheight="0" alink="#000000" link="#000000" vlink="#000000" onload="on_init()">
	<blockquote>
	<DIV align="left" style="padding-left:20px; padding-top:10px">

	<form action=/boaform/formWapiMode method="post" name="WapiMode">
	<table border="0" cellpadding="4" cellspacing="0">
		<tr>
			<td width="55%">WAPI 证书数量:</td><td>
			<input type="radio" name="wapimode" value=2 id="wapimode" onClick="show_two_cert()">两个&nbsp;&nbsp;
			<input type="radio" name="wapimode" value=3 id="wapimode" onClick="show_three_cert()">三个
			<input type=hidden value="/net_wlan_wapiinstallcert.asp" name="submit-url">
			<input type="hidden" name="postSecurityFlag" value=""></td>
		</tr>
	</table>
	</form>

	<form action=/boaform/admin/formWapiInstallCert0  enctype="multipart/form-data" method="post" name="InstallCaCert">
	<table border="0" cellpadding="4" cellspacing="0">
		<tr id="show_InstallCaCert" style="display:">
			<td width="25%">CA  证书:</td><td>
			<input type="file" value="浏览..." name="ca_binary" size=20>
			<input type="button" onclick=sendClicked(this.form)  value="证书导入" name="send">&nbsp;&nbsp;
			<input type="reset"  value="重置" name="reset">
			<input type=hidden value="/net_wlan_wapiinstallcert.asp" name="submit-url"></td>
		</tr>
	</table>
	</form>

	<form action=/boaform/admin/formWapiInstallCert1  enctype="multipart/form-data" method="post" name="InstallAsuCert">
	<table border="0" cellpadding="4" cellspacing="0">
		<tr id="show_InstallAsuCert" style="display:">
			<td width="25%">ASU 证书:</td><td>
			<input type="file" value="浏览..." name="asu_binary" size=20>
			<input type="button" onclick=sendClicked(this.form)  value="证书导入" name="send">&nbsp;&nbsp;
			<input type="reset"  value="重置" name="reset">
			<input type=hidden value="/net_wlan_wapiinstallcert.asp" name="submit-url"></td>
		</tr>
	</table>
	</form>

	<form action=/boaform/admin/formWapiInstallCert2  enctype="multipart/form-data" method="post" name="InstallUserCert2">
	<table border="0" cellpadding="4" cellspacing="0">
		<tr id="show_InstallUserCert2" style="display:">
			<td width="25%">USR 证书(AP):</td><td>
			<input type="file" value="浏览..." name="user_binary" size=20>
			<input type="button" onclick=sendClicked(this.form)  value="证书导入" name="send">&nbsp;&nbsp;
			<input type="reset"  value="重置" name="reset">
			<input type=hidden value="/net_wlan_wapiinstallcert.asp" name="submit-url"></td>
		</tr>
	</table>
	</form>

	<form action=/boaform/admin/formWapiInstallCert3  enctype="multipart/form-data" method="post" name="InstallAsueCert">
	<table border="0" cellpadding="4" cellspacing="0">
		<tr id="show_InstallAsueCert" style="display:">
			<td width="25%">ASUE 证书(Client):</td><td>
			<input type="file" value="浏览..." name="user_binary" size=20>
			<input type="button" onclick=sendClicked(this.form)  value="证书导入" name="send">&nbsp;&nbsp;
			<input type="reset"  value="重置" name="reset">
			<input type=hidden value="/net_wlan_wapiinstallcert.asp" name="submit-url"></td>
		</tr>
	</table>
	</form>

	</DIV>
	</blockquote>
</body>
<%addHttpNoCache();%>
</html>