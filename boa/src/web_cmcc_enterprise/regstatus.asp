<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<!--系统默认模板-->
<html>
<HEAD>
<TITLE>快速装维</TITLE>
<META http-equiv=pragma content=no-cache>
<META http-equiv=cache-control content="no-cache, must-revalidate">
<META http-equiv=Content-Language content=zh-cn>
<META http-equiv=Content-Type content="text/html"; charset=utf-8>
<meta name="mobile-web-app-capable" content="yes">
<meta name="viewport" content="width=device-width, initial-scale=1.0, minimum-scale=1.0, maximum-scale=1.0, user-scalable=no"/>
<meta name="renderer" content="webkit">
<meta http-equiv="pragma" content="no-cache">
<meta http-equiv="Cache-Control" content="no-siteapp">
<meta http-equiv="expires" content="0">
<meta name="format-detection" content="telephone=no">
<link rel="stylesheet" href="style/ont_quick.css"/>
<link rel="stylesheet" type="text/css" href="style/amazeui.min.css"/>
<link rel="stylesheet" type="text/css" href="style/common.css"/>
<script src="js/jquery.min.js"></script>
<script src="js/amazeui.min.js"></script>
<script src="js/base64_code.js"></script>
<!--系统公共css-->
<STYLE type=text/css>
@import url(/style/default.css);
</STYLE>
<link rel="stylesheet" type="text/css" href="/style/regstatus.css">
<script type="text/javascript">

<% initWanVoipStatus(); %>
var locStr = location.href;
var skipVoip = locStr.indexOf("voipskip");

function redirect_web_auto()
{
	 
	$("#confg_ok").hide();
	$("#blue").css("width","100%");
	$("#reg_note").html("100%");
	$("#reminder").css({"color":"green"});
	$("#reminder").html("网关配置失败，请重新进行认证与配置");
	$("#foot").show();
}

function redirect_web()
{
	if(wan ==1 && voip ==1)
	{
		$("#confg_ok").hide();
		$("#blue").css("width","100%");
		$("#reg_note").html("100%");
		$("#reminder").css({"color":"green"});
		$("#reminder").html("配置成功！");
		setTimeout("window.location.href = \"app_download_gatewayapp.asp\";", 3000);
	}
	else if(wan ==1 && voip ==0)
	{
		$("#blue").css("width","50%");
		$("#reg_note").html("网关注册配置中...50%");
		$("#wan_imgcheck").css({"background-image":"url(../image/quick_ok.png)"});
		$("#wan_notecheck").css({"color":"green"});
		$("#wan_notecheck").html("网络配置成功!");
		$("#voip_imgcheck").css({"background-image":"url(../image/quick_error.png)"});
		$("#voip_notecheck").css({"color":"red"});
		$("#voip_notecheck").html("语音配置失败!");
		if(skipVoip != -1)
		{
			$("#reminder").css({"color":"green"});
			$("#reminder").html("配置成功！");
			setTimeout("window.location.href = \"app_download_gatewayapp.asp\";", 3000);
		}
		else
		{
			$("#reminder").html("请重新进行认证及配置");
			$("#foot").show();
		}
	}
	else
	{
		$("#blue").css("width","20%");
		$("#reg_note").html("网关注册配置中...20%");
		$("#wan_imgcheck").css({"color":"red","background-image":"url(../image/quick_error.png)"});
		$("#wan_notecheck").css({"color":"red"});
		$("#wan_notecheck").html("网络配置失败!");
		$("#voip_imgcheck").css({"color":"red","background-image":"url(../image/quick_error.png)"});
		$("#voip_notecheck").css({"color":"red"});
		$("#voip_notecheck").html("语音配置失败!");
		$("#reminder").html("请重新进行认证及配置");
		$("#foot").show();
	}
}
var status_str1 = "正在连接网络...20%";
var status_str2 = "网络连接成功，正在注册语音业务...40%";

function web_init()
{
	if(timeout || (wan == 1 && voip == 1))
	{
		redirect_web();
		return;
	}
	$("#progress").show();
	if(wan == 0 && voip == 0)
	{
		$("#blue").css("width","20%");
		$("#reg_note").html("正在连接网络...20%");
	}
	else if(wan == 1 && voip == 0)
	{
		$("#blue").css("width","40%");
		$("#reg_note").html("网络连接成功，正在注册语音业务...40%");
	}
	
	setTimeout("window.location.reload()", 5000);
	
} 

function OnCancel()
{
	window.location.href = "app_download_gatewayapp.asp";		
}

function quickconfm()
{
	if(autocfg == 1)
	{
		window.location.href = "certification.asp";
	}
	else
	{
	if(wan == 0)
	{
		window.location.href = "network.asp";		
	}
	else if(voip  == 0)
	{
		window.location.href = "cmcc_voip_quick_setup.asp";		
	}
	}
}

function onload() {
 
	if(autocfg == 1)
	{
 
		redirect_web_auto();
	$("#quick_befbtn").click(function(){
		OnCancel();
	});
	
	$("#quick_nextbtn").click(function(){
		quickconfm();
	});
	}
	else
	{
 
		web_init();
	
		$("#quick_befbtn").click(function(){
		OnCancel();
	});
	
	$("#quick_nextbtn").click(function(){
		quickconfm();
	});
	}
};

//]]>
</script>
</head>
<body class="body_bg" style="background-color:#ebebeb;" onload="onload()">

<header data-am-widget="header" class="am-header am-header-default">
    <h1 class="am-header-title">
            网关注册
    </h1>
</header>

<div id="x_quick_setup" class="x_main_content">

<div style="height:30px"></div>

<div id="quickconfig_img"></div>

<div id="progress" class="progress" style="display: block;">
	<span class="blue" id="blue" style="width: 20%;"></span>
</div>
<div style="height: 10px">
</div>
<div>
	<span id="reg_note">正在连接网络...20%</span>
</div>

<div style="height: 50px">
</div>

<div id="confg_ok">
	<ul class="x_form_line3" onmouseover="$H('');" onmouseout="$H();">
		<li id="wan_imgcheck" class="x_form_caption3"></li>
		<li id="wan_notecheck" class="x_form_input3"></li>
	</ul>
	<ul class="x_form_line3" onmouseover="$H('');" onmouseout="$H();">
		<li id="voip_imgcheck" class="x_form_caption3"></li>
		<li id="voip_notecheck" class="x_form_input3"></li>
	</ul>
</div>
<div id="reminder"></div>

<div id="foot" style="display:none;">
	<input id="quick_befbtn" name="quick_befbtn" class="quick_befbtn" value="取消" type="button">
	<input id="quick_nextbtn" name="quick_nextbtn" class="quick_nextbtn" value="确认" type="button">
</div>
</div>


</span></body></html>
