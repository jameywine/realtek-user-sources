<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<!--绯荤粺榛樿妯℃澘-->
<html>
<head>
<title>中国联通-逻辑ID 注册</title>
<meta http-equiv=pragma content=no-cache>
<meta http-equiv=cache-control content="no-cache, must-revalidate">
<meta http-equiv=content-type content="text/html; charset=utf-8">
<meta http-equiv=content-script-type content=text/javascript>
<!--系统公共css-->
<style type=text/css>
@import url(/style/default_yo.css);
</style>
<!--系统公共脚本-->
<SCRIPT language="javascript" src="/common.js"></SCRIPT>
<script language="javascript" type="text/javascript">
var over;
var loid;
var password;
var registered;
var provinceType;
var pageIndex=0;
var loid_allow_empty = <% checkWrite("loid_allow_empty"); %>;
over = 0;
registered = 0;
loid = "";
password = "";
provinceType = 0;

<% initE8clientUserRegPage(); %>
/********************************************************************
**          on document load
********************************************************************/
function on_init()
{
	//document.getElementById("normaldisplay").style.display = "none";
	//document.getElementById("normaldisplay1").style.display = "none";
	//document.getElementById("attestation").style.display = "none";
	//document.getElementById("loidTab").style.display = "block";

	//var normaldisplay = document.getElementById("normaldisplay");
	//var normaldisplay1 = document.getElementById("normaldisplay1");
	var attestation = document.getElementById("attestation");
	var regbutton = document.getElementById("regbutton1");

	if(registered == 1 && (document.referrer == null ||(document.referrer.indexOf('usereg_inside_loid_cmcc_ln.asp') == -1))) {
		//normaldisplay.style.display = "none";
		//normaldisplay1.style.display = "none";
		attestation.style.display = "none";
		document.getElementById("errordisplay").style.display = "block";
		document.getElementById("over_msg").style.display = "none";
		document.getElementById("registered_msg").style.display = "";
		//document.getElementById("attestation").style.display = "none";
		//document.getElementById("errordisplay1").style.display = "block";
		//document.getElementById("over_msg1").style.display = "none";
	//	document.getElementById("registered_msg1").style.display = "block";
		regbutton.disabled = "disabled";
	}
	else if (over == 1) {
		normaldisplay.style.display = "none";
		//normaldisplay1.style.display = "none";
		attestation.style.display = "none";
		document.getElementById("errordisplay").style.display = "block";
		document.getElementById("over_msg").style.display = "block";
		document.getElementById("registered_msg").style.display = "none";
		document.getElementById("attestation").style.display = "none";
		//document.getElementById("errordisplay1").style.display = "block";
		//document.getElementById("over_msg1").style.display = "block";
		//document.getElementById("registered_msg1").style.display = "none";
	} else {
		normaldisplay.style.display = "block";
		//normaldisplay1.style.display = "block";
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
		
		//document.getElementById("password2").value = password;
	}
}

function reset_loid()
{
	document.getElementById("loid").value = "";
	document.getElementById("password").value = "";
	document.getElementById("loid1").value = "";
	document.getElementById("password1").value = "";
	//document.getElementById("password2").value = "";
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
		alert("逻辑ID\"" + loid.value + "\"存在无效字符或长度不在1-24字节之间，请重新输入!");
		loid.focus();
		return false;
	}

	if(pageIndex==0){
		document.getElementById("loid").value = loid.value;
		document.getElementById("password").value = password.value;
		if (loid.value == '') {
			alert('逻辑ID不能为空');
			return false;
		}
	}
	
	else if(pageIndex==1){
		document.getElementById("loid").value = "";
		document.getElementById("password").value = password2.value;
		
		if (password2.value == '') {
			alert('password不能为空');
			return false;
		}
	}

		
	regbutton.disabled = true;
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	document.getElementById("form").submit();
	return true;
}
</script>
</head>
<body onLoad="on_init();">
<form id="form" action=/boaform/formUserReg method=POST onsubmit="return on_submit()">
		<div align="center" id="errordisplay" class="bgerror" style="display: none;">
				<table class="back_login" width="808" height="70">
				<tr>
					<td width="400" align="left"></td>
					<td width="80" align="left">设备型号:</td>
					<td width="150" align="left"><% getInfo("devModel"); %></td>
					<td width="178" align="right"><a href="admin/login_yo_admin.asp">返回登录界面</a></td>
				</tr>
			</table>
			<p id="over_msg" class="msg_tex" style="display: none;">
				<font size="5" align="left">超过最大重试次数，请联系10010号</font>
			</p>
			<p id="registered_msg" class="msg_tex" style="display: none;">
				<font size="5" align="left">已注册成功，无需再注册</font>
			</p>	
		</div>
		<div class="bggreen" id="attestation">	
		
			<table class="back_login" width="808" height="70">
				<tr>
					<td width="400" align="left"></td>
					<td width="80" align="left">设备型号:</td>
					<td width="150" align="left"><% getInfo("devModel"); %></td>
					<td width="178" align="right"><a href="admin/login_yo_admin.asp">返回登录界面</a></td>
				</tr>
			</table>
			<table width="808" class="loid_info">
				<tr height="70">
					<td colspan="3"> </td>
				</tr>
				<tr>
					<td colspan="3">
						<table>
							<tr>
								<td style="padding-left:80px;" width="340">家庭网关终端逻辑ID注册提示:</td>
								<td width="55" style="font-size:12px;">逻辑ID</td>
								<td width="328" style="font-size:12px;">
								<input class="loid" value="" style="width: 90px; " size="10" type="text" name="loid1" id="loid1" maxlength="27"/>
								</td>
							</tr>
						</table>
					</td>
					
				</tr>
				<tr>
					<td width="420">
						<div style="width:405px;">
							<table class="loid_remind">
								<tr>
									<td style="padding-left:40px;">
										1.请插紧光纤，检查并确认光信号灯已处于熄灭状态<br>
										2.准确输入“逻辑ID”和“密码”，点击确定进行注册<br>
										3.在注册业务下发过程中（10分钟内）不要断电，不要拔掉光纤线。<br>
										4.本注册功能仅用于新设备的认证及业务下发，已正常再用设备请勿重新注册。
									</td>
								
								</tr>
							</table>
						</div>
					</td>
					<td width="55">
					密码:
					</td>
					<td width="335">
						<input class="loidpas" style="width: 90px;"  value="" type="text" name="password1" id="password1" maxlength="27" /></td>
				</tr>
			
				<tr>
					<td colspan="3"> 
						<div class="power_status"> 
							<table>
							   <tr style="font-size: 14px;"> 
									<td colspan="5" >
									发送光功率:<% ponGetStatus("tx-power"); %>
									</td>
								</tr>
								
								<tr style="font-size: 14px; "> 
									<td colspan="5" >
									接收光功率:<% ponGetStatus("rx-power"); %>
									</td>
								</tr>
								<% show_LAN_linkstatus(); %>
						   </table>
						</div>
						<div class="button_reg">
							<table>
								<tr>
									<td>
										<input style="background-color:transparent; border:0px black solid; " id="regbutton1" value="注册" type="submit">
									</td>
									<td style="padding-left:65px;">
										<input style="background-color:transparent; border:0px black solid; " value="重置" name="reset" type="reset">
									</td>
								</tr>
							</table>
						</div>
					</td>
				</tr>
			</table>
			<input type="hidden" name="loid" id="loid" value=''>
			<input type="hidden" name="password" id="password" value=''>
			<input type="hidden" name="submit-url" value="/useregresult_yo.asp">
			<input type="hidden" name="postSecurityFlag" value="">
		</div>	

	<input type='hidden' name='csrftoken' value='b8f008b7afa29c46a3e617aed1a72c62' />
</form>
</body>

</html>