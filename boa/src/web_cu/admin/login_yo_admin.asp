<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<HTML>
<HEAD>
<TITLE>Unicom</TITLE>
<META http-equiv=pragma content=no-cache>
<META http-equiv=cache-control content="no-cache, must-revalidate">
<META http-equiv=content-type content="text/html; charset=utf-8">
<META http-equiv=content-script-type content=text/javascript>
<style type=text/css>
@import url(/style/default_yo.css);
</style>
<SCRIPT language="javascript" src="/common.js"></SCRIPT>
<script type="text/javascript" src="/base64_code.js"></script>
<script type="text/javascript"> 
var loginFlag = 0;

function on_submit() 
{
	if (loginFlag)
		return 1;
	
	with ( document.forms[0] ) {
		{
			//username.value = username1.value;
			psd.value = psd1.value;
		}
		if(username.value.length <= 0) {
			alert("请输入用户名!");
			return;
		}		
		if(psd.value.length <= 0) {
			alert("密码为空，请输入密码!");
			return;
		}

		loginFlag = 1;
		psd.value = encode64(psd.value);
		psd1.disabled = true;
		
		postTableEncrypt(document.forms[0].postSecurityFlag, document.cmlogin);
		submit();
	}
}
function reg_button(){
	document.cookie = "RegPageStatus=0";	
	document.cookie = "RegPagetimeoutcount=0";	
	top.window.location.href='/usereg_ln.asp';
	return true;
}

function buttonreset()
{
	document.getElementById('username').value="";
	document.getElementById('psd').value="";
	return true;
}
function changefield(){
	document.getElementById('psd1').type = 'password';
}
</script>
</head>
<body>
	<div id="bgimages_b"  class="bgbgreg">
		<p class="model">设备型号:<% getInfo("devModel"); %></p>
		<div style=" position:absolute;  margin-top:130px ; margin-left:384px "> 	
			<form action=/boaform/admin/formLogin method=POST name="cmlogin">
				<table style="position: relative" borderColor="#e7e7e7" height="146" cellSpacing="0" cellPadding="0"  bgColor="" border="0" width="387" >
					<tr>
						<td width="85" height="41" align="right" class="account">维护账号</td>
						<td width="10">  </td>
						<td width="292">
							<input class="account_input" id="username"  name="username" size="20"> 
						</td>
					</tr>
					<tr>
						<td align="right" height="41" class="account">密码</td>
						<td width="10">  </td>
						<td>
							<input id="psd1" class="account_input" type="text" onfocus="changefield();" name="psd1" size="20" value="">
						</td>
					</tr>
					<tr>
						<td height="30" align=left colSpan=3> 
							<input class="input_btn" type="button" value="登录"   onclick="return on_submit();"/>
							<input class="input_btn_r" id="btnReset" onClick="buttonreset()" type="button" value="重置" />	
							<input class="input_btn_reg" id="reg_btn_id"  name="reg_btn" type="button"  value="设备注册" onClick="reg_button()" />
						</td>
					</tr>
				</table>
				<input  type="hidden" NAME="submit.htm" value="login_yo_admin.asp">
				<input type="hidden" name="psd" id="psd" value=''>
			<!--	
				<input type="hidden" name="username" id="username"  value="<% getInfo("super-user"); %>"/>	
				
			-->
				<input type="hidden" name="postSecurityFlag" value="">	
			</form>
		</div>
		
  <div class="div_visite"> 
		<table cellspacing="10" border="0" height="80">
		   <tr style="font-size: 16px; "> 
				<td colspan="5" >
				发送光功率:<% ponGetStatus("tx-power"); %>
				</td>
			</tr>
			
			<tr style="font-size: 16px; "> 
				<td colspan="5" >
				接收光功率:<% ponGetStatus("rx-power"); %>
				</td>
			</tr>
			<% show_LAN_linkstatus(); %>
	   </table>
	</div>

</div>

</body>
</html>
