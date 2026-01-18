<!DOCTYPE html>
<!-- Copyright (c) Realtek Semiconductor Corp., 2003. All Rights Reserved. -->
<html>
<head>
<meta http-equiv="Content-Type" content="text/html" charset="utf-8">
<link rel="stylesheet" type="text/css" href="/admin/reset.css">
<link rel="stylesheet" type="text/css" href="/admin/base.css">
<link rel="stylesheet" type="text/css" href="/admin/style.css">
<script type="text/javascript" src="rollups/md5.js"></script>
<script type="text/javascript" src="php-crypt-md5.js"></script>
<SCRIPT language="javascript" src="/common.js"></SCRIPT>
<SCRIPT>
function onlogin(obj)
{
	<% passwd2xmit(); %>
	obj.isclick = 1;
	postTableEncrypt(document.cmlogin.postSecurityFlag, document.cmlogin);	
}
function mlhandle()
{
	postTableEncrypt(document.formML.postSecurityFlag, document.formML);
	//document.formML.submit();
	submit();
	//parent.location.reload();
}

function frmLoad() {
	document.getElementById('username').focus();
}
function ranNum(min, max) 
{
    return Math.random() * (max - min) + min;
}
function drawCircle(canvasId, canvasW, canvasH, num, r, min, max)
{
    for (var i = 0; i < num; i++) 
    {
        canvasId.beginPath();

        canvasId.arc(ranNum(0, canvasW), ranNum(0, canvasH), r, 0, 2 * Math.PI);

        canvasId.fillStyle = ranColor(min, max);
        canvasId.fill();
        canvasId.closePath();
    }
}

function ranColor(min, max)
{
    var r = ranNum(min, max);
    var g = ranNum(min, max);
    var b = ranNum(min, max);
    var hex='#';
    var col=r<<16|g<<8|b;
    hex+=col.toString(16);
    return hex;

    //return `rgb(${r},${g},${b})`;
}
function drawBg(canvasId, canvasW, canvasH, min, max) 
{
    // background color
    canvasId.fillStyle = ranColor(min, max);
    //fill color
    canvasId.fillRect(0, 0, canvasW, canvasH);
}
function drawLine(canvasId, canvasW, canvasH, num, min, max)
{
        for (var i = 0; i < num; i++) 
        {
            canvasId.beginPath();
            canvasId.moveTo(ranNum(0, canvasW), ranNum(0, canvasH));
            canvasId.lineTo(ranNum(0, canvasW), ranNum(0, canvasH));
            canvasId.strokeStyle = ranColor(min, max);
            canvasId.stroke();
            canvasId.closePath();
        }
 }
function drawText(canvasId, canvasW, canvasH, passwordDefault, fsMin, fsMax, frMin, frMax, min, max)
{
        var str = "";
        for (var i = 0; i < passwordDefault.length; i++) {
        
            var fs = ranNum(fsMin, fsMax);
            canvasId.font = fs + "px Verdana";
            canvasId.fillStyle = ranColor(min, max);

            canvasId.save();

            canvasId.translate((canvasW-20) / passwordDefault.length * i+ 10, 0);
            canvasId.rotate(ranNum(frMin, frMax) * Math.PI / 180);
            canvasId.fillText(passwordDefault[i], 0, (canvasH + fs) / 2.5, canvasW /(passwordDefault.length));

            canvasId.restore();
        }
 }

function drawPasswordCanva()
{
	var ctx = document.getElementById("passwordTip").getContext("2d");
        var ctxW = document.getElementById("passwordTip").clientWidth;
        var ctxH = document.getElementById("passwordTip").clientHeight;
        var passwordShown = <%checkWrite("passwordShown");%>;

        ctx.clearRect(0, 0, 205, 30);
        drawBg(ctx, ctxW, ctxH, 200, 255);
        drawCircle(ctx, ctxW, ctxH, 15, 5, 200, 255);
        drawLine(ctx, ctxW, ctxH, 10, 0, 255);
        drawText(ctx, ctxW, ctxH, passwordShown, 15, 28, -10, 10, 50, 100);
}
function refreshTip()
{
	drawPasswordCanva();
}
</SCRIPT>
</head>

<body onload="return frmLoad()" id="login_body">
<center>
<form action=/boaform/admin/formLogin method=POST name="cmlogin">
<div class="loginBox">
 <div class="login_left_bg"></div>
 <div class="loginCtr">
  <h2><%multilang(LANG_USER);%><%multilang(LANG_LOGIN);%></h2>
  <table>
   <tr>
    <td><% multilang(LANG_USER); %><% multilang(LANG_NAME); %>:</td>
    <td><input type="text" id="username" name="username"/></td>
   </tr>
   <tr>
    <td><% multilang(LANG_PASSWORD); %>:</td>
    <td><input name="password" id="password" type="password"/></td>
   </tr>
   <% checkWrite("defaultPswTip"); %>
   <tr>
    <td colspan="2" align="center">
    <input id="loginBtn" name="save" onClick="return onlogin(this)" type="submit" value="<% multilang(LANG_LOGIN); %>" class="link_bg">
    <input id="rewBtn" type="reset" value="<% multilang(LANG_RESET); %>" class="link_bg" autocomplete="off" >
    <input type="hidden" value="/admin/login.asp" name="submit-url">
    <input type="hidden" name="postSecurityFlag" value="">
    </td>
   </tr>
  </table>
 </div>
 <div class="login_right_bg"></div>
</div>
</form>
</center>

<CENTER>
<form action=/boaform/admin/formLoginMultilang method=POST name="formML">
<div id="multi_lang_div" style="display:none">
 <div class="loginBox">
  <table border="0" bgcolor="#FFFFFF">
   <tr>
    <td>
    <% checkWrite("loginSelinit"); %>
    <input type="hidden" value="/admin/login.asp" name="submit-url">
    <input type="hidden" name="postSecurityFlag" value="">
    </td>
   </tr>
  </table>
</div>
</div>
<script>
	var passwordFlag=<%checkWrite("passwordFlag");%>;
	if(passwordFlag == 1)
		drawPasswordCanva();
	<% DisplayMultiLang(); %>
</script>
</form>
</CENTER>

</BODY>
</HTML>
