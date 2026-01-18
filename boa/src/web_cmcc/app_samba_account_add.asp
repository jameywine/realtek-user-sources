<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<!--系统默认模板-->
<HTML>
<HEAD>
<TITLE>USB存储共享</TITLE>
<style type="text/css">
        .child { position: absolute; bottom: 20; left:50%; margin-left:-150px; }
</style>
<META http-equiv=pragma content=no-cache>
<META http-equiv=cache-control content="no-cache, must-revalidate">
<META http-equiv=content-type content="text/html; charset=utf-8">
<META http-equiv=content-script-type content=text/javascript>
<!--系统公共css-->
<STYLE type=text/css>
@import url(/style/default.css);
</STYLE>
<!--系统公共脚本-->
<SCRIPT language="javascript" src="common.js"></SCRIPT>
<script type="text/javascript" src="share.js"></script>
<STYLE type=text/css>
@import url(/style/default.css);
</STYLE>
<SCRIPT language="javascript" type="text/javascript">
var rcs = new Array();
with(rcs){<% listUsbDevices(); %>}
/********************************************************************
**          on document load
********************************************************************/
function addOptionToSelect(sel, txt, val) {
    var opt = document.createElement('option');
    opt.appendChild( document.createTextNode(txt) );
    
    if ( typeof val === 'string' ) {
        opt.value = val;
    }
    
    sel.appendChild(opt);
    return;
}

function removeAllOptions(sel) {
    var len, par;
    
    len = sel.options.length;
    for (var i=len; i; i--) {
        par = sel.options[i-1].parentNode;
        par.removeChild( sel.options[i-1] );
    }
}

function on_init()
{
	var sel = document.getElementById('saveDir');
	removeAllOptions(sel);
	
	for(var i = 0; i < rcs.length; i++)
	{
		addOptionToSelect(sel, rcs[i].path, rcs[i].path);
	}
	addOptionToSelect(sel, "预设", "预设");
/*
	while(document.samba.saveDir.options.length >= 1)
		{document.samba.saveDir.options.remove(0);}

	for(var i = 0; i < rcs.length; i++)
	{
		document.samba.saveDir.options.add(new Option(rcs[i].path, rcs[i].path));
	}
	document.samba.saveDir.options.add(new Option("预设", ""));
	*/
}
function postSamba( username, password, path, writable, select )
{
	document.samba.username.value=username;
	document.samba.password.value=password;
	document.samba.saveDir.value=path;
	document.samba.writable.value=writable;
	document.samba.select_id.value=select;	
}

function addClick(obj)
{
	if (document.samba.username.value=="") {
		alert("用户名不能是空的!");
		document.samba.username.focus();
		return false;
	}
	
	if (document.samba.password.value=="" ) {
		alert("密码不能是空的!");
		document.samba.password.focus();
		return false;
	}
	obj.isclick = 1;
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	return true;
}

function backMain()
{
	window.location.href='/app_samba_account.asp';
}

function checkChange(cb)
{
	if(cb.checked==true){
		cb.value = 1;
	}
	else{
		cb.value = 0;
	}
}	
</SCRIPT>
</head>

<body topmargin="0" leftmargin="0" marginwidth="0" marginheight="0" alink="#000000" link="#000000" vlink="#000000" onLoad="on_init()">
<blockquote>
<DIV align="left" style="padding-left:20px; padding-top:5px">

<form id="form" action=/boaform/formSambaAccount method=POST name="samba">
<div class="tip" style="width:90% ">
	<br>输入用户名、密码、目录与(或)目录可读写，然后点击“确定”添加记录到用户表中。<br>	
</div>
<table border=0 width="600" cellspacing=4 cellpadding=0>
  <tr>
      <td width="30%">用户名:</td>
      <td width="70%"><input type="text" name="username" size="30" maxlength="30"></td>
  </tr>
  <tr>
      <td width="30%">密码:</td>
      <td width="70%"><input type="text" name="password" size="30" maxlength="30"></td>
  </tr>
  <tr>
      <td width="30%">目录:</td>
      <td width="70%"><select size="1" name="saveDir" id="saveDir"></select></td>
  </tr>
  <tr>
      <td width="30%"><input type="checkbox" name="writeable" value=0 onChange="checkChange(this)"></td>
      <td width="70%">目录可读写</td>
  </tr>
  <input type="hidden" value="" name="select_id">
</table>
 <div class="child">
  <tr>
  <center>
		<input class="btnsaveup"  type="submit" value="确定" name="addSamba" onClick="return addClick(this)">&nbsp;&nbsp;
		<input class="btndeleup_2"  type="button" value="取消" name="delSamba" onclick="backMain()">&nbsp;&nbsp;
		<input type="hidden" value="/app_samba_account.asp" name="submit-url">
		<input type="hidden" name="postSecurityFlag" value="">
  </center>
  </tr>
 </div>
</form>
</DIV>
</blockquote>
</body>

</html>
