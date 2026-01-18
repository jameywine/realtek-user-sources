<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<html style="background-color: #ffffff;">
<head>
    <meta http-equiv="Content-Type" content="text/html; charset=utf-8" />
    <title id="title">快速装维</title>
    <meta name="mobile-web-app-capable" content="yes">
    <meta name="viewport" content="width=device-width, initial-scale=1.0, minimum-scale=1.0, maximum-scale=1.0, user-scalable=no"/>
    <meta name="renderer" content="webkit">
    <meta http-equiv="pragma" content="no-cache">
    <meta http-equiv="Cache-Control" content="no-siteapp">
    <meta http-equiv="expires" content="0">
    <meta name="format-detection" content="telephone=no">
    <link rel="alternate icon" type="image/png" href="image/favicon.png"/>
    <link rel="stylesheet" href="style/amazeui.min.css"/>
    <link rel="stylesheet" href="style/common.css"/>
    <link rel="stylesheet" href="style/certification.css"/>
    <script src="js/jquery.min.js"></script>
    <script src="js/amazeui.min.js"></script>
</head>
<body class="body_bg">
	<span style="font-size:12px;">
		<header data-am-widget="header" class="am-header am-header-default">
		<div id="div_title_info">
		<span id="device_name"><% getInfo("devType"); %></span>
		<hr width="100%" size="1" style="color:#c5c2c2"><!-- color颜色，size大小 -->&nbsp;
		</div>
		</header>
<meta name="viewport" content="width=device-width,maximum-scale=1.3,user-scalable=no">
<style type="text/css">
</style>
<div id="x_quick_setup" class="x_main_content">
<div id="quick_info">
<div style="height: 30px">
</div>
<div id="quick_main">
<div id="quick_img"></div>
	<div style="height: 50px">
	</div>
	<div id="quick_note">
		<ul class="x_form_line2">
			<li class="x_form_caption2">设备类型</li>
			<li class="x_form_input2" id="dev_type"><% getInfo("devModel"); %></li>
		</ul>
		<ul class="x_form_line2">
			<li class="x_form_caption2">设备SN</li>
			<li class="x_form_input2" id="eqsn"><% getInfo("rtk_serialno_enterprise"); %></li> 
		</ul>
		<ul class="x_form_line2">
			<li class="x_form_caption2">MAC地址</li>
			<li class="x_form_input2" id="mac"><% getInfo("elan_mac_addr_enterprise"); %></li>
		</ul>
	</div>
	<div id="quick_act">
		<input type="button" id="snreg" name="snreg" class="regbtn" value="SN认证" onclick="location.href='/cetifization_SN.asp';"><br><br>
		<div style="height: 10px">
		</div>
		<input type="button" id="pwdreg" name="pwdreg" class="regbtn" value="PASSWORD认证" onclick="location.href='/cetifization_pwd.asp';">
		<input type="button" id="loidreg" name="loidreg" class="regbtn" value="LOID认证" style="display: none;">
	</div>
	<div align="right" class="am-u-sm-6" style="text-align: right;float: right;">
			<button type="button" class="am-btn am-round" onclick="location.href='/network.asp';">跳过</button>
	</div>
</div>
</div>
</div>
</span>
</body>
</html>
