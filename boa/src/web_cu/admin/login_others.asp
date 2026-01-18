<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<HTML>
<HEAD>
<TITLE>Unicom</TITLE>
<META http-equiv=pragma content=no-cache>
<META http-equiv=cache-control content="no-cache, must-revalidate">
<META http-equiv=content-type content="text/html; charset=utf-8">
<META http-equiv=content-script-type content=text/javascript>
<style type=text/css>
@import url(/style/default.css);
</style>
<SCRIPT language="javascript" src="/common.js"></SCRIPT>
<script type="text/javascript" src="/base64_code.js"></script>
<script type="text/javascript" src="md5.js"></script>
<SCRIPT language="javascript" type="text/javascript">

var password_encrypt_flag= <% checkWrite("password_encrypt_flag"); %>;
var nonce_s_str = <% checkWrite("nonce"); %>;
var nonce_c_str = "";
var password_encrypt;
var realm = <% checkWrite("realm"); %>;


function RndNum(n){
	var rnd="";
	for(var i=0;i<n;i++)
		rnd+=Math.floor(Math.random()*10);
	return rnd;
}

function myKeyDown(e) 
{
	var code;

	if (!e) {
		e = window.event;
	}

	if (e.keyCode) {
		code = e.keyCode;
	} else if (e.which) {
		code = e.which;
	}

	if (code == 13) {
		on_submit();
	}

	return true;
}

document.onkeydown = myKeyDown;
if (document.captureEvents) document.captureEvents(Event.KEYDOWN);

function on_submit() 
{

	with ( document.forms[0] ) {
		psd.value = psd1.value;
		
		if(psd.value.length <= 0) {
			alert("密码为空，请输入密码!");
			return;
		}

		if(password_encrypt_flag)
		{	
			nonce_c_str = RndNum(12);
			nonce_s.value = nonce_s_str;
			nonce_c.value = nonce_c_str;
			password_encrypt = hex_md5(username.value + ":"  + realm + ":" + psd1.value);
			psd.value = hex_md5(password_encrypt + ":" + nonce_s.value + ":" + nonce_c.value);
		}
		
		loginFlag = 1;
		psd.value = encode64(psd.value);
		psd1.disabled = true;
		postTableEncrypt(document.forms[0].postSecurityFlag, document.cmlogin);
		
		submit();
	}
}
function key_submit()
{
	if(event.keyCode ==13)
	on_submit();
}
function changefield(){
	document.getElementById('psd1').type = 'password';
}
</SCRIPT>
</head>
<body>
<form action=/boaform/admin/formLogin method=POST name="cmlogin" autocomplete="off">
<div class="Unicom_bg" onKeyDown = "key_submit()">
	<div class="logo_cu">
		<img src="../image/logo_cu.png" alt="中国联通">
	</div>	<div class="login_admin" style="padding-top:100px;">
		<a style="padding-right:0;" class="others" href="#"></a>
		<p>其他账户</p>
		<div class="login_ipt">
			<input class="paswd" name="psd1" id="psd1" type="text" onfocus="changefield();" maxlength="64">
			<input class="paswd_go" type="button" name="paswd_go" value=" " onclick="return on_submit()"/>
		</div>
		<input class="back" type="button" name="back" value="返回" onclick="window.location='login.asp'">	
		<input type="hidden" name="psd" id="psd" value=''>	
		<input type="hidden" name="username" id="username"  value="<% getInfo("normal-user"); %>"/>	
		<input  type="hidden" NAME="submit.htm?login_others.asp" value="Send">
		<input type="hidden" name="postSecurityFlag" value="">
	</div>
	<div class="logo_footer"> 
		<p class="site">网上营业厅 www.10010.com  &nbsp;&nbsp; 客服热线10010  &nbsp;&nbsp; 充值专线10011</p>
		<img class="logo_right" src="../image/bottom.png" alt="智慧沃家">
	</div>
</div>
<input type="hidden" name="nonce_s" id="nonce_s" value=''>
<input type="hidden" name="nonce_c" id="nonce_c" value=''>
</form>
</body>
</html>
