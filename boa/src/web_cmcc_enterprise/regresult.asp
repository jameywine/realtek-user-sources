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
<link rel="stylesheet" type="text/css" href="/style/regresult.css">
<script type="text/javascript">

<% initOltRegisterStatus(); %>
var locStr = location.href;


function redirect_web()
{
	if(pwdreg ==1)
	{
		$("#reminder").html("Password认证成功！");
		setTimeout("window.location.href = \"network.asp\";", 3000);
	}
	else if(snreg ==1)
	{
		
		$("#reminder").html("SN认证成功！");
		setTimeout("window.location.href = \"network.asp\";", 3000);
	}
	else if(timeout == 1)
	{
		$("#reminder").html("认证失败");
		setTimeout("window.location.href = \"certification.asp\";", 3000);
	}
}

function web_init()
{
	if(pwdreg==1 || snreg==1 || timeout==1)
	{
		redirect_web();
		return;
	}
	$("#reminder").html("正在注册olt");
	setTimeout("window.location.reload()", 5000);
} 


//]]>
</script>
</head>
<body class="body_bg" style="background-color:#ebebeb;" onload="web_init()">

<header data-am-widget="header" class="am-header am-header-default">
    <h1 class="am-header-title">
            网关注册
    </h1>
</header>

<div id="x_quick_setup" class="x_main_content">

<div style="height:30px"></div>

<div id="quickconfig_img"></div>

<div id="reminder"></div>

</div>


</span></body></html>
