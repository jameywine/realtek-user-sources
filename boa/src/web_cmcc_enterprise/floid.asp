<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<html>
<head>
<title>网关设备注册</title>
<meta http-equiv="Content-Type" content="text/html; charset=utf-8" />
<link href="/style/ont.css" type="text/css" rel="stylesheet" />
<script type="text/javascript" src="/js/common.js"></script>
<script type="text/javascript" src="/js/jquery.js"></script>
<link rel="stylesheet" type="text/css" href="/style/floid.css">
<!--系统公共脚本-->
<script language="javascript" type="text/javascript">
var over;
var loid;
var password;
var registered;
var provinceType;
var pageIndex=0;
var loid_allow_empty = <% checkWrite("loid_allow_empty"); %>;
var loid_enable = <% getInfo("web_loid_enable"); %>;
<% initE8clientUserRegPage(); %>

/********************************************************************
**          on document load
********************************************************************/
function on_init()
{
	document.getElementById("normaldisplay").style.display = "none";
	document.getElementById("normaldisplay1").style.display = "none";
	document.getElementById("passwordTab").style.display = "none";
        document.getElementById("loidTab").style.display = "none";
        if(loid_enable==0){
                document.getElementById("passwordTab").style.display = "block";
                document.getElementById("loidTab").style.display = "none";
        }
        else{
                document.getElementById("passwordTab").style.display = "none";
                document.getElementById("loidTab").style.display = "block";
        }
	<% checkWrite("web_loid_page_enable_js"); %>

	var normaldisplay = document.getElementById("normaldisplay");
	var normaldisplay1 = document.getElementById("normaldisplay1");
	var regbutton = document.getElementById("regbutton1");
	
	reset_loid();
	
	if(registered == 1) {
		normaldisplay.style.display = "none";
		normaldisplay1.style.display = "none";
		document.getElementById("errordisplay").style.display = "block";
		document.getElementById("over_msg").style.display = "none";
		document.getElementById("registered_msg").style.display = "block";
		document.getElementById("errordisplay1").style.display = "block";
		document.getElementById("over_msg1").style.display = "none";
		document.getElementById("registered_msg1").style.display = "block";
		regbutton.disabled = true;
	}
	else if (over == 1) {
		normaldisplay.style.display = "none";
		normaldisplay1.style.display = "none";
		document.getElementById("errordisplay").style.display = "block";
		document.getElementById("over_msg").style.display = "block";
		document.getElementById("registered_msg").style.display = "none";
		document.getElementById("errordisplay1").style.display = "block";
		document.getElementById("over_msg1").style.display = "block";
		document.getElementById("registered_msg1").style.display = "none";
	} else {
		normaldisplay.style.display = "block";
		normaldisplay1.style.display = "block";
		document.getElementById("errordisplay").style.display = "none";
		document.getElementById("registered_msg").style.display = "none";
		document.getElementById("errordisplay1").style.display = "none";
		document.getElementById("registered_msg1").style.display = "none";
		
		document.getElementById("loid").value = loid;
		document.getElementById("password").value = password;

		document.getElementById("loid1").value = loid;
		document.getElementById("password1").value = password;
		
		document.getElementById("password2").value = password;
	}
}

function reset_loid()
{
	document.getElementById("loid").value = "";
	document.getElementById("password").value = "";
	document.getElementById("loid1").value = "";
	document.getElementById("password1").value = "";
	document.getElementById("password2").value = "";
}

function sji_checkpppacc(username, smin, smax)
{
	var str = username;
	if(typeof username == "undefined")return false;
	if(typeof smin != "undefined" && username.length < smin)return false;
	if(typeof smax != "undefined" && username.length > smax)return false;

	//var pattern = /^([a-zA-Z0-9%@.,~+=_*&])+$/;
	for (var i=0; i<str.length; i++) {
		if ((str.charAt(i) >= '0' && str.charAt(i) <= '9') || (str.charAt(i) >= 'A' && str.charAt(i) <= 'Z') || (str.charAt(i) >= 'a' && str.charAt(i) <= 'z') ||
		   (str.charAt(i) == '.') || (str.charAt(i) == ':') || (str.charAt(i) == '-') || (str.charAt(i) == '_') || (str.charAt(i) == ' ') || (str.charAt(i) == '/') || (str.charAt(i) == '@') ||
		   (str.charAt(i) == '!') ||(str.charAt(i) == '~') ||(str.charAt(i) == '#') ||(str.charAt(i) == '$') ||(str.charAt(i) == '%') ||(str.charAt(i) == '^') ||(str.charAt(i) == '&') ||
		   (str.charAt(i) == '*') ||(str.charAt(i) == '(') ||(str.charAt(i) == ')') ||(str.charAt(i) == '+') ||(str.charAt(i) == '=') ||(str.charAt(i) == '?') ||(str.charAt(i) == '>') ||
		   (str.charAt(i) == '<') )
			continue;
		return false;
	}
	return true;
}

/********************************************************************
**          on document submit
********************************************************************/
function on_submit() 
{
	var loid = document.getElementById("loid1");
	var password = document.getElementById("password1");
	var password2 = document.getElementById("password2");
	var regbutton = document.getElementById("regbutton1");

	if(loid_allow_empty == 1 && loid.value==''){
	}
	else if (sji_checkpppacc(loid.value, 1, 24) == false) {
		loid.focus();
		alert("逻辑 ID\"" + loid.value + "\"存在无效字符或长度不在1-24字节之间，请重新输入！");
		return false;
	}

	if(loid_enable==0){
		document.getElementById("loid").value = "";
		document.getElementById("password").value = password2.value;
	}
	else if(loid_enable==1){
		document.getElementById("loid").value = loid.value;
		document.getElementById("password").value = password.value;
	}
		
	regbutton.disabled = true;

	document.getElementById("form").submit();
	return true;
}

function openTab(evt, tabName) {
    // Declare all variables
    var i, tabcontent, tablinks;

    // Get all elements with class="tabcontent" and hide them
    tabcontent = document.getElementsByClassName("tabcontent");
    for (i = 0; i < tabcontent.length; i++) {
        tabcontent[i].style.display = "none";
    }

    // Get all elements with class="tablinks" and remove the class "active"
    tablinks = document.getElementsByClassName("tablinks");
    for (i = 0; i < tablinks.length; i++) {
        tablinks[i].className = tablinks[i].className.replace(" active", "");
    }

    // Show the current tab, and add an "active" class to the button that opened the tab
    document.getElementById(tabName).style.display = "block";
    evt.currentTarget.className += " active";
	if(tabName=="passwordTab"){
		pageIndex = 0;
	}
	else if(tabName=="loidTab"){
		pageIndex = 1;
	}
}
</script>
</head>
<body class="body_bg" onLoad="on_init();">
<div style="height: 10px">
</div>

<div id="reg_bg">
<div id="reg_back">
	<a href="/admin/login.asp">返回登录页面</a>
</div>

<div id="reg_title">
	<p>设备注册</p>
</div>

<div id="reg_main">

<div id="reg_act">
<form id="form" action="/boaform/formUserReg_inside_menu_pwd" method="POST">
	<div id="passwordTab">
		<div align="center" id="errordisplay1">
			<p id="over_msg1" style="display: none;">	
				<br><br><br><br><br>
				<font color="white" size="5" align="left">超过最大重试次数，请联系 10086 号</font>
			</p>
			<p id="registered_msg1" style="display: none;">
				<br><br><br><br><br>
				<font color="white" size="5" align="left">已注册成功，无需再注册</font>
			</p>	
		</div>
		<div id="normaldisplay1">
			<h4>网关终端设备注册提示:</h4>
			<ul>
				<li>请插紧光纤并确认光信号灯已处于熄灭状态</li>
				<li>准确输入“Password”，点击“确定”进行注册</li>
				<li>在注册及业务下发过程中（10 分钟内）不要断电、不要拨光纤</li>
				<li>本注册功能仅用于新设备的认证及业务下发，已正常在用设备请勿重新注册</li>
			</ul>
		</div>
		<ul id="reg_ponpass">
			<li id="userinfo_pass">
			<label>Password</label>
			<input type='password' id="password2" name="password2" maxlength="24" size="24" style="width:150px; height:30px;" value="">
			</li>
		</ul>
	</div>
	<div id="loidTab">
		<div align="center" id="errordisplay">
			<p id="over_msg" style="display: none;">
				<br><br><br><br><br>
				<font color="white" size="5" align="left">超过最大重试次数，请联系 10086 号</font>
			</p>
			<p id="registered_msg" style="display: none;">
				<br><br><br><br><br>
				<font color="white" size="5" align="left">已注册成功，无需再注册</font>
			</p>	
		</div>
		<div id="normaldisplay">
		<h4>网关终端设备注册提示:</h4>
		<ul>
			<li>请插紧光纤并确认光信号灯已处于熄灭状态</li>
			<li>准确输入“逻辑Id和密码“，点击“确定”进行注册</li>
			<li>在注册及业务下发过程中（10 分钟内）不要断电、不要拨光纤</li>
			<li>本注册功能仅用于新设备的认证及业务下发，已正常在用设备请勿重新注册</li>
		</ul>
		</div>
		<div id="reg_ponpass">
			<label>逻辑 ID：</label>
			<input type="text" id="loid1" name="loid1" maxlength="24" size="24" value="">
		</div>
		<div id="reg_ponpass">
			<label>密码：</label>
			<input type='password' id="password1" name="password1" maxlength="24" size="24" value="">
		</div>
	</div>
	<div id="reg_btn">
		<input class="btn_reg" type="submit" id="regbutton1" name="regbutton1" value="确定" onClick="on_submit()">&nbsp;&nbsp;
		<input class="btn_reg" type="button" value="重置" onClick="reset_loid();">
	</div>
	
	<tr>
	<td>
		<input type="hidden" name="loid" id="loid" value=''>
		<input type="hidden" name="password" id="password" value=''>
		<input type="hidden" name="submit-url" value="/useregresult_pwd.asp">
	</td>
	</tr>
</div>
</div>
</form>
</div>

<div id="reg_service" style="display:none">
	<p>中国移动客服热线：</p>
</div>
</div>

<div id="div_login_copyright">
京ICP备05002571号＠中国移动通讯版权所有
</div>
<script>
// Get the element with id="loidbtn" and click on it
//document.getElementById("loidbtn").click();
</script>
</body>
<%addHttpNoCache();%>
</html>
