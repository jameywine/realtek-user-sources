<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<!--系统默认模板-->
<html>
<head>
<title>中国联通-逻辑ID注册</title>
<META http-equiv=pragma content=no-cache>
<META http-equiv=cache-control content="no-cache, must-revalidate">
<META http-equiv=content-type content="text/html; charset=utf-8">
<meta http-equiv=content-script-type content=text/javascript>
<!--系统公共css-->
<style type=text/css>
@import url(/style/default.css);
</style>
<style>
.loid{
    background: url(../image/loid.png) no-repeat;
    border: 0 none !important;
    width: 324px;
    color: #898989;
    height: 50px !important;
    padding-left: 50px;
	margin-bottom: 10px;
	-webkit-box-shadow:0 0 0 50px transparent inset;
}
.loid_reg{
	width: 330px;
    margin: 0 auto;
    display: inline-block;
}
.btns{
    background: #4b4a4a;
    border-radio: 5px;
    border-radius: 10px;
    padding: 4px 20px;
    border: 0 none;
    color: #898989;
    margin-top: 15px;
	cursor:pointer;
}
.loidpas{
	height: 53px !important;
    background: url(../image/pass_input.png) no-repeat;
    border: 0 none !important;
    padding-left: 50px;
	color:#898989;
	font-size:14px;
	width:250px;
	-webkit-box-shadow:0 0 0 50px transparent inset;
}
.loid_remind{
    text-align: left;
    position: absolute;
    bottom: 60px;
    left: 20px;
}
.loid_remind p{
    color: #c0c0c0;
	font-size: 14px;
}
#errordisplay{
    margin: 0 auto;
    width: 500px;
    text-align: center;
    padding-top: 230px;
}
#back_error{
	position: absolute;
    top: 0;
    right: 20px;
}
#back_error input{
	background: 0 none;
    border: 0;
    font-size: 20px;
	color:#c0c0c0;
}
.login_admin{
/*	position: absolute;
    top: 0;
    left: 475px;*/
}
.msg_tex{
    background: url(../image/error_icon.png) no-repeat;
    width: 510px;
    height: 101px;
    padding-left: 130px;
    padding-top: 33px;
    font-size: 19px;
    margin: 0 auto;
    position: absolute;
    left: 400px;
    top: 280px;
    text-align: left;
}
#back_error input {
    background: 0 none;
    border: 0;
    font-size: 20px;
    color: #c0c0c0;
}

/* Style the tab */
div.tab {
	width:100%;
    display:inline-block;
}

/* Style the buttons inside the tab */
div.tab li {
    padding:9px 15px;
    display:inline-block;
    border-radius:3px 3px 0px 0px;
    background:#292929; 
    border: 1px solid #5f5f5f;
    border-bottom: none;
	color:#FFFFFF;
    font-size:11px;
    font-weight:600;
    transition:all linear 0.15s;
	cursor: pointer;
}

/* Create an back tablink class */
div.tab li.back {
    background: none;
    color: #fff;
    border: 0 none;
}

/* Style the tab content */
.tabcontent {
    display: none;
    padding: 6px 12px;
    border: 1px solid #5f5f5f;
    border-top: none;
	color:#FFFFFF;
	background:#292929;
	position: relative;
	-moz-border-radius-bottomright: 10px;
	-moz-border-radius-bottomleft: 10px;
	-webkit-border-bottom-right-radius: 10px;
	-webkit-border-bottom-left-radius: 10px;
	border-bottom-right-radius: 10px;
	border-bottom-left-radius: 10px;
}

input[type="button"].BtnApply {
	background:#292929; 
	border:none; color:#FFFFFF;
	height:30px; min-width:90px;
	font-size:11px;
	line-height:11px;
	-webkit-border-radius: 4px;
	-moz-border-radius: 4px;
	border-radius: 4px;
	cursor:pointer;
}

input[type="submit"].BtnApply {
	background:#292929; border:none; color:#FFFFFF;
	height:30px; min-width:90px;
	font-size:11px;
	line-height:11px;
	-webkit-border-radius: 4px;
	-moz-border-radius: 4px;
	border-radius: 4px;
	cursor:pointer;
}

.tex_inpt input{
	height: 30px;
	width: 350px;
	border-radius: 5px;
	border: solid 1px #e9e9e9;
	outline: none;
	font-size: 15px;
	padding-left: 10px;
}
.usereg{
	margin: 0 auto;
}
.idreg{
	background:  url(../image/idreg.png) no-repeat;
	width:107px;
	height:110px;
	display: inline-block;
}
.login_idreg{
    padding-top: 20px;
    text-align: center;
}
.tab li.active{
    color: #ea9216;
}
</style>
<!--系统公共脚本-->
<script language="javascript" src="/urlEncodeGBK.js"></script>
<script language="javascript" src="/common.js"></script>
<script type="text/javascript" src="/base64_code.js"></script>
<script language="javascript" type="text/javascript">
var over;
var loid;
var password;
var registered;
var provinceType;
var pageIndex=0;
var loid_allow_empty = <% checkWrite("loid_allow_empty"); %>;
<% initE8clientUserRegPage(); %>

/********************************************************************
**          on document load
********************************************************************/
function on_init()
{
	document.getElementById("normaldisplay").style.display = "none";
	document.getElementById("normaldisplay1").style.display = "none";
	document.getElementById("attestation").style.display = "none";
	document.getElementById("loidTab").style.display = "block";

	var normaldisplay = document.getElementById("normaldisplay");
	var normaldisplay1 = document.getElementById("normaldisplay1");
	var attestation = document.getElementById("attestation");
	var regbutton = document.getElementById("regbutton1");

	if(registered == 1 && (document.referrer == null ||(document.referrer.indexOf('usereg_inside_loid_cmcc.asp') == -1))) {
		normaldisplay.style.display = "none";
		normaldisplay1.style.display = "none";
		attestation.style.display = "none";
		document.getElementById("errordisplay").style.display = "block";
		document.getElementById("over_msg").style.display = "none";
		document.getElementById("registered_msg").style.display = "block";
		//document.getElementById("errordisplay1").style.display = "block";
		//document.getElementById("over_msg1").style.display = "none";
	//	document.getElementById("registered_msg1").style.display = "block";
		regbutton.disabled = true;
	}
	else if (over == 1) {
		normaldisplay.style.display = "none";
		normaldisplay1.style.display = "none";
		attestation.style.display = "none";
		document.getElementById("errordisplay").style.display = "block";
		document.getElementById("over_msg").style.display = "block";
		document.getElementById("registered_msg").style.display = "none";
		//document.getElementById("errordisplay1").style.display = "block";
		//document.getElementById("over_msg1").style.display = "block";
		//document.getElementById("registered_msg1").style.display = "none";
	} else {
		normaldisplay.style.display = "block";
		normaldisplay1.style.display = "block";
		attestation.style.display = "block";
		document.getElementById("errordisplay").style.display = "none";
		document.getElementById("over_msg").style.display = "none";
		document.getElementById("registered_msg").style.display = "none";
		//document.getElementById("errordisplay1").style.display = "none";
		//document.getElementById("registered_msg1").style.display = "none";
		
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
	var regbutton2 = document.getElementById("regbutton2");

	if(loid_allow_empty == 1 && loid.value==''){

	}
	else if (sji_checkpppacc(loid.value, 1, 24) == false && pageIndex == 0) {
		alert("逻辑 ID\"" + loid.value + "\"存在无效字符或长度不在1-24字节之间，请重新输入！");
		loid.focus();
		return false;
	}

	if(pageIndex==0){
		document.getElementById("loid").value = loid.value;
		document.getElementById("password").value = password.value;
		if (loid.value == '') {
			alert('逻辑 ID 不能为空');
			return false;
		}
	}
	
	else if(pageIndex==1){
		document.getElementById("loid").value = "";
		document.getElementById("password").value = password2.value;
		
		if (password2.value == '') {
			alert('password 不能为空');
			return false;
		}
	}

		
	regbutton.disabled = true;
	postTableEncrypt(document.forms[0].postSecurityFlag, document.form);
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
	if(tabName=="loidTab"){
		pageIndex = 0;
	}
	else if(tabName=="passwordTab"){
		pageIndex = 1;
	}
}
</script>
</head>
<body leftmargin="0" topmargin="0" onLoad="on_init();">
<form id="form" action=/boaform/formUserReg method=POST onsubmit="return on_submit()" name="form">
	<div class="Unicom_bg">
		<div class="logo_cu">
			<img src="../image/logo_cu.png" alt="中国联通">
		</div>
		<div class="backlogin"><a id="login_font" href="admin/login.asp">返回登录页面</a></div>	
		<div align="center" id="errordisplay">
			<p id="over_msg" class="msg_tex" style="display: none;">
				<font color="white" size="5" align="left">超过最大重试次数，请联系 10010 号</font>
			</p>
			<p id="registered_msg" class="msg_tex" style="display: none;">
				<font color="white" size="5" align="left">已注册成功，无需再注册</font>
			</p>	
		</div>	
<div id="attestation">
	<table cellspacing="0" width="530" align="center" class="usereg">
		<tr>
		<td>
			<div class="tab">
			<% checkWrite("web_loid_page_password_enable"); %>
			</div>
			
	<div id="loidTab" class="tabcontent" align="left">								

	<div align="left" id="normaldisplay">
	<div class="login_idreg">
		<a style="padding-right:0;" class="idreg" href="#"></a>
		<p>逻辑ID注册</p>
		<div class="loid_reg">
		    <input class="loid" value="逻辑ID" size="10" type="text" name="loid1" id="loid1" maxlength="27"/><br><br>
			<input class="loidpas" value=" " type="text" name="password1" id="password1" maxlength="27" />
			<input class="paswd_go" type="submit" id="regbutton1" value=" " >	
			<input class="btns" type="reset" value="重置" name="reset" >	<br><br><br>						
		</div>												
					</div>
				</div>
			</div>
			<div id="passwordTab" class="tabcontent" align="left">				
				<div align="left" id="normaldisplay1">						
					<div class="login_idreg">
						<a style="padding-right:0;" class="idreg" href="#"></a> 
							<p>Password 认证</p>
							<div class="loid_reg">			
								<input class="loidpas" value="" type="text" name="password2" id="password2" maxlength="27" />
								<input class="paswd_go" type="submit" id="regbutton2" value=" ">	
								<input class="btns" type="reset" value="重置" name="reset"><br><br><br>						
							</div>												
					</div>
				</div>

			</div>
		</td>
	</tr>
	</table>	
</div>	

	<div class="loid_remind">
		<p>家庭网关终端逻辑ID注册提示：</p>
		<p>1.请插紧光纤，检查并确认光信号灯已处于熄灭状态<p>
		<p>2.准确输入“逻辑ID”和“密码”，点击确定进行注册<p>
		<p>3.在注册业务下发过程中（10分钟内）不要断电，不要拔掉光纤线。<p>
		<p>4.本注册功能仅用于新设备的认证及业务下发，已正常再用设备请勿重新注册。<p>
	</div>			

	<div class="logo_footer"> 
		<p class="site">网上营业厅 www.10010.com  &nbsp;&nbsp; 客服热线10010  &nbsp;&nbsp; 充值专线10011</p>
		<img class="logo_right" src="../image/bottom.png" alt="智慧沃家">	 
	</div>
		
		<input type="hidden" name="loid" id="loid" value=''>
		<input type="hidden" name="password" id="password" value=''>
		<input type="hidden" name="submit-url" value="/useregresult.asp">
		<input type="hidden" name="postSecurityFlag" value="">
	</div>

</form>
<script>
// Get the element with id="loidbtn" and click on it*/
document.getElementById("loidbtn").click();  
</script>
</body>
<%addHttpNoCache();%>
</html>