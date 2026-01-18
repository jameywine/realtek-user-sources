<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<html style="background-color: #ffffff;">
<head>
    <meta http-equiv="Content-Type" content="text/html; charset=utf-8" />
    <title id="title">设备认证</title>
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
	<form id="form3" action="/boaform/formUserReg_inside_menu_h5" method="post">
	<div id="quick_act">
		<div id="loid_reg" style="display: none;">
			<input type="text" id="username" name="username" class="userinfo_pw" placeholder="请输入逻辑ID" onkeypress="return OnKeyPress(event, X_INPUT_PASSWD);"><br><br>
		</div>
		<div id="pwd_regSN">
			<input type="text" id="passwordSN" name="passwordSN" class="userinfo_pw" disabled='disabled' placeholder="<% getInfo("rtk_serialno_enterprise"); %>" ><br><br>
		</div>
		<div id="pwd_reg" style="display: none;">
			<input type="text" id="password" name="password" class="userinfo_pw" value="<% getInfo("rtk_serialno_enterprise"); %>" ><br><br>
		</div>
		<div style="height: 10px">
		</div>
		<input type="button" id="befbtn" name="befbtn" class="befbtn" value="上一步" onclick="location.href='/certification.asp';">
		<input type="submit" id="regbutton" name="regbutton" class="nextbtn" value="下一步">
		<input type="hidden" name="submit-url" value="/regresult.asp">
        <input type="hidden" id="regtype" name="regtype" value="sn">
	</div>
	</form>
</div>



</div></div>
	</span>
</body>

</html>
