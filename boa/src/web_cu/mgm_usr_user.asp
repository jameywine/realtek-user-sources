<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<!--系统默认模板-->
<html>
<head>
<title>用户管理</title>
<meta http-equiv=pragma content=no-cache>
<meta http-equiv=cache-control content="no-cache, must-revalidate">
<meta http-equiv=content-type content="text/html; charset=utf-8">
<meta http-equiv=content-script-type content=text/javascript>
<!--系统公共css-->
<style type=text/css>
@import url(/style/default.css);
</style>
<!--系统公共脚本-->
<script type="text/javascript" src="admin/md5.js"></script>
<script language="javascript" src="common.js"></script>
<script type="text/javascript" src="base64_code.js"></script>
<script language="javascript" type="text/javascript">

var cgi = new Object();
var username = "<% getInfo("normal-user"); %>";
var realm = <% checkWrite("realm"); %>;
var password_encrypt_flag= <% checkWrite("password_encrypt_flag"); %>;
<% initPageMgmUser(); %>

/********************************************************************
**          on document load
********************************************************************/
function changefield(){
	if (!cgi.issu)
		document.getElementById('oldPasswd').type = 'password';
	document.getElementById('newPasswd').type = 'password';
	document.getElementById('affirmPasswd').type = 'password';
}
function on_init()
{
	changefield();
	sji_docinit(document, cgi);
	if (cgi.issu)
		lstin.deleteRow(1);
	//if(cgi.modify_success)
	//	document.getElementById("success_prompt").style = "";	
}

/********************************************************************
**          on document submit
********************************************************************/
function checkpasswd(passwd)
{
	var cnt = 0;
	var i;
	var regExp = [/\d+/, /[A-Z]+/, /[a-z]+/, /[(\ )(\~)(\!)(\@)(\#) (\$)(\%)(\^)(\&)(\*)(\()(\))(\-)(\_)(\+)(\=) (\[)(\])(\{)(\})(\|)(\\)(\;)(\:)(\')(\")(\,)(\.)(\/)(\`) (\<)(\>)(\?)(\)]+/];

	for (i = 0; i < regExp.length; i++)
	{
		if(regExp[i].test(passwd))
			cnt++;
	}

	if(cnt >= 3)
		return true;

	return false;
}

function on_submit()
{
	with (document.forms[0]) {
		if (!cgi.issu) {
			if (oldPasswd.value.length <= 0) {
				oldPasswd.focus();
				alert("旧密码不能为空，请输入密码!");
				return;
			}
			oldPasswd.value = encode64(oldPasswd.value);
		/*	if (oldPasswd.value.length <= 7) {
				oldPasswd.focus();
				alert("旧密码长度不能小于8，请输入密码!");
				return;
			}
			if (oldPasswd.value.length >= 64) {
				oldPasswd.focus();
				alert("旧密码长度不能大于63，请输入密码!");
				return;
			}
			if (checkpasswd(oldPasswd.value) == false) {
				oldPasswd.focus();
				alert("旧密码错误，请重新输入密码!");
				return;
			}
		*/
			if(password_encrypt_flag)
			{
				oldPasswd.value = hex_md5(username + ":"  + realm + ":" + oldPasswd.value);
			}
		}

		if (newPasswd.value.length <= 0) {
			newPasswd.focus();
			alert("新密码不能为空，请输入新密码!");
			return;
		}
		if (newPasswd.value.length < 8) {
			newPasswd.focus();
			alert("新密码长度不能小于8，请输入新密码!");
			return;
		}
		if (newPasswd.value.length > 16) {
			newPasswd.focus();
			alert("新密码长度不能大于16，请输入新密码!");
			return;
		}
		if(checkpasswd(newPasswd.value) == false)
		{
			newPasswd.focus();
			alert("新密码必须至少满足大写字母、小写字母、数字、特殊符号4类中的3类");
			return;
		}
		if (affirmPasswd.value.length <= 0) {
			affirmPasswd.focus();
			alert("确认密码不能为空，请输入确认密码!");
			return;
		}
		if (newPasswd.value != affirmPasswd.value) {
			affirmPasswd.focus();
			alert("新密码和确认密码不匹配，请重新输入确认密码!");
			return;
		}

		if(password_encrypt_flag)
		{
			newPasswd.value = hex_md5(username + ":"  + realm + ":" + newPasswd.value);
			affirmPasswd.value = hex_md5(username + ":"  + realm + ":" + affirmPasswd.value);
		}
		
		//document.getElementById("success_prompt").style = "";
		if (cgi.issu) 
			alert("密码修改成功!");

		newPasswd.value = encode64(newPasswd.value);
		affirmPasswd.value = encode64(affirmPasswd.value);
		postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
		submit();

	}
}
</script>
</head>

<!-------------------------------------------------------------------------------------->
<!--主页代码-->
<body topmargin="0" leftmargin="0" marginwidth="0" marginheight="0" alink="#000000" link="#000000" vlink="#000000" onLoad="on_init();">
	<blockquote>
		<div align="left" style="padding-left:20px; padding-top:5px">
			<form id="form" action="/boaform/admin/formPasswordSetup" method="post">
					<br>
					<table id="lstin" border="0" cellpadding="0" cellspacing="0" width = "100%">
						<tr>
							<TD width = "30%" height="26">用户名：</TD>
                              <TD ><SELECT >
                              <option id=oldUsername style="WIDTH: 115px"  size=1 name=oldUsername value = "r"><% getInfo("normal-user"); %></option>
                                  
                              </SELECT></TD>
						<tr>
							<td>旧密码:</td>
							<td><input type="text" onfocus="changefield();" id="oldPasswd" name="oldPasswd" autocomplete="off" size="20" maxlength="64" style="width:200px"></td>
						</tr>
						<tr>
							<TD>新密码：</TD>
							<td><input type="text" onfocus="changefield();" id="newPasswd" name="newPasswd" autocomplete="off" size="15" maxlength="64" style="width:200px"></td>
						</tr>
						<tr>
							<TD>确认新密码：</TD>
							<td><input type="text" onfocus="changefield();" id="affirmPasswd" name="affirmPasswd" autocomplete="off" size="15" maxlength="64" style="width:200px"></td>
						</tr>
						<tr id="success_prompt" style="display:none">
							<td style="color:#0000ff;font-weight:bold">密码修改成功</td>
						</tr>
					</table>
				</div>
				<!-- <hr align="left" class="sep" size="1" width="90%"> -->
				
				<br><br><br><br><br><br><br><br><br><br><br><br><br><br><br><br><br><br><br><br><br>
				<td colspan="2"><P align=center>
				<input type="button" class="btnsaveup1" value="确定" onclick="on_submit();">&nbsp;&nbsp;
				<button class="btnsaveup2" type="reset" onclick="window.location.reload()" value="Cancel">取消</button>
				<input type="hidden" name="submit-url" value="/mgm_usr_user.asp">
				<input type="hidden" name="postSecurityFlag" value="">

				</P></td>
			</form>
		</div>
	</blockquote>
</body>
<%addHttpNoCache();%>
</html>
