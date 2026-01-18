<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<html>
<head>
<title><% multilang(LANG_CMCC_INTEGRATED_ENTERPRISE_GATEWAY); %></title>
<meta http-equiv="Content-Type" content="text/html; charset=utf-8" />
<link rel="stylesheet" type="text/css" href="/style/login.css">
<script type="text/javascript" src="/js/common.js"></script>
<script type="text/javascript" src="/js/jquery.js"></script>
<script type="text/javascript" src="/js/url.js"></script>
<script type="text/javascript" src="/js/md5.js"></script>
<script type="text/javascript" src="/js/base64_code.js"></script>
<script type="text/javascript"> 
//<![CDATA[
var Ont={}
<% initProductInfo(); %>

var LoginCfg = {
	X_Username : "",
	XPasswdTip : "",
	XSuperHasLogin : 0,
	XCommonHasLogin : 0,
	XHasLogin : 0,
	localAccount : 0,
	region : ""
}
LoginCfg.XUsername = "useradmin";
LoginCfg.XPasswdTip = '';
LoginCfg.XSuperHasLogin = '0';
LoginCfg.XCommonHasLogin = '0';
LoginCfg.XHasLogin = '0';
LoginCfg.localAccount = '1';
LoginCfg.region = "GENERAL";


var FloidCfg = {}
<% initFloidCfg(); %>


var LoidConfig = {}
<%initLoidConfigCfg(); %>

var loginFlag = 0;
var password_encrypt_flag= <% checkWrite("password_encrypt_flag"); %>;
var password_encrypt;

if (window.top != window.self) {
// in a frame
	window.top.location.href = "/admin/login.asp";
} 

function login_init()
{
	$S("XWebPageName", "index");
	//$S("username", LoginCfg.XUsername);
	$("#username").focus();
	/*
	if (LoginCfg.XHasLogin == 1 && LoginCfg.localAccount == 1) {
		$("#div_login_stop").show();
		$("#div_login_background").hide();
	} else {
		$("#div_login_stop").hide();
		$("#div_login_background").show();
	}
	*/
	if (navigator.appVersion.indexOf("MSIE 6.0") != -1)
	{
		//$("#x_foot5").width(24);
	}
	if(FloidCfg.display_floid){	
		$("#reg").attr("style", "display:block");
		$("#login").attr("style", "");
	}
	else{
		$("#reg").attr("style", "display:none");
		$("#login").attr("style", "margin-left: 41px;");
		}
	var webdevicename="<% multilang(LANG_WELCOME_USE); %>," + Ont.Webdevicename + " <% multilang(LANG_INTEGRATED_ENTERPRISE_GATEWAY); %>";
	$("#device_name").html(webdevicename);
}

function OnReset()
{
	$S("username", "");
	$S("psd1", "");
}

function OnLogin()
{
	if (loginFlag)
		return 1;
		
	with ( document.forms[0] ) {
		if(username.value.length <= 0) {
			alert("<% multilang(LANG_USER_NAME_CANNOT_BE_EMPTY); %>");
			$("#username").focus;
			return;
		}
		if(psd1.value.length <= 0) {
			alert("<% multilang(LANG_PASSWORD_CANNOT_BE_EMPTY); %>");
			$("#psd1").focus;
			return;
		}
		//setpass();
		psd.value = psd1.value;
		if(password_encrypt_flag)
		{
			psd.value = encode64(psd.value);
		}
		psd1.disabled = true;
		//alert("psd.value " + psd.value);
		loginFlag = 1;
			
		postTableEncrypt(document.forms[0].postSecurityFlag, document.cmlogin);
		
		submit();
	}
}

function OnUserEnter(e)
{
	var k = 0;

	if (window.event)
	{
		k = e.keyCode;
	}
	else if (e.which)
	{
		k = e.which;
	}

	if (k == 13)
	{
		$("#psd1").focus();
	}
}

function OnEnter(e)
{
	var k = 0;

	if (window.event)
	{
		k = e.keyCode;
	}
	else if (e.which)
	{
		k = e.which;
	}

	if (k == 13)
	{
		OnLogin();
	}
}

function OnReg()
{
	if (FloidCfg.ont_status == 0)
	{
		if (FloidCfg.ont_result == 0 || FloidCfg.ont_result == 1)
		{
			if(Ont.ProvinceCode == "AH" && Ont.DisableLoidCfg != 1)
				alert("<% multilang(LANG_DEVICE_ALREADY_REGISTERED); %>（LOID:"+LoidConfig.loid+"）,<% multilang(LANG_NEED_TO_RE_REGISTER); %>");
			else
				alert("<% multilang(LANG_DEVICE_ALREADY_REGISTERED); %>，<% multilang(LANG_NO_NEED_TO_REGISTER); %>");
			return;
		}
	}
	if (FloidCfg.ont_status == 5)
	{
		if(Ont.ProvinceCode == "AH" && Ont.DisableLoidCfg != 1)
			alert("<% multilang(LANG_DEVICE_ALREADY_REGISTERED); %>（LOID:"+LoidConfig.loid+"）,<% multilang(LANG_NEED_TO_RE_REGISTER); %>");
		else
			alert("<% multilang(LANG_DEVICE_ALREADY_REGISTERED); %>，<% multilang(LANG_NO_NEED_TO_REGISTER); %>");
		return;
	}
	window.top.location.href = "/floid.asp";
	return;
}

$(function() {
	login_init();
	
	$("#username").keypress(function(event){
		OnUserEnter(event);
	});
	
	$("#psd1").keypress(function(event){
		OnEnter(event);
	});
	
	//$("#login").click(function(){
	//	OnLogin();
	//});
	//$("#reg").click(function(){
	//	OnReg();
	//});
});

//]]>
</script>
</head>
<body>
<div style="height: 0px">
</div>

<div id="div_login_stop" style="display:none">
	<div style="height: 50px">
	</div>
	<h2><% multilang(LANG_ERROR_ANOTHER_USER_HAVE_LOGINED_IN_USING_THIS_ACCOUNTONLY_ONE_USER_CAN_LOGIN_USING_THIS_ACCOUNT_AT_THE_SAME_TIME); %></h2>
</div>

<div id="div_login_background">

<div id="div_login_info">	
	<span id="device_name"></span>
</div>

<div id="div_login_top">
	<img class="login_logo" src="/images/cmcc_login.png">
	<br/><span><% multilang(LANG_WELCOME_USE_SPACE); %></span><span style="font-weight:bold;">  <% multilang(LANG_INTEGRATED_ENTERPRISE_GATEWAY); %></span>
</div>

<div id="div_login_app">
<!--
	<img src="images/app.png" width="200" height="200">
	<div>手机客户端</div>
	-->
</div>

<form id="cmlogin" name="cmlogin" method="post" action=/boaform/admin/formLogin>
<input type="hidden" id="XWebPageName" name="XWebPageName" value="" />
<div style="width:100%;align:center">  
<table id="div_login_ok">
<tr align="center" valign="middle">
	<!--<td width="35%">用户帐号:</td>-->
	<td><input id="username" name="username" type="text" maxlength="24" placeholder="<% multilang(LANG_INPUT_USERNAME); %>" /></td>
</tr>
<tr align="center" valign="middle">
	<!--<td>用户密码:</td>-->
	<td><input id="psd1" name="psd1" type="password" maxlength="24" placeholder="<% multilang(LANG_ENTER_PASSWORD); %>" /></td>
</tr>
</table>
</div>

<div id="div_login_button">
	<a id="login" href="javascript: OnLogin()"><% multilang(LANG_LOGIN); %></a>
	<a id="reg" href="javascript: OnReg()"><% multilang(LANG_REGISTER); %></a>
</div>
<input type="hidden" name="psd" id="psd" value=''>
<input type="hidden" name="postSecurityFlag" value="">
</form>
</div>

<div id="div_login_copyright">
京ICP备05002571号＠中国移动通讯版权所有
</div>
</body>
</html>
