<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<!--系统默认模板-->
<HTML>
<HEAD>
<TITLE>USB存储共享</TITLE>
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
<SCRIPT language="javascript" type="text/javascript">

function postSamba( username, password, path, writable, select )
{
	document.samba.username.value=username;
	document.samba.password.value=password;
	document.samba.path.value=path;
	document.samba.writable.value=writable;
	document.samba.select_id.value=select;	
}

function changeListMenu()
{
	//var i=0;
	//var lstmenu = parent.document.getElementById("lstmenu").rows[0].cells[0];
	//lstmenu.innerHTML = "<br><p>&nbsp;&nbsp;<a id=\"thirdmenufont"+i+"\" onClick=\"on_thirdmenu(" + i + ")\"; style=\"color:#fff45c\" href=\"" + "app_samba_account.asp" + "\", target=\"contentIframe\">" + "USB存储共享" + "</a></p>";
	window.location.href="app_samba_account_add.asp";	
}

function on_deleteClick(obj)
{
	if(deleteClick() == false)
		return false;
	obj.isclick = 1;
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	return true;
}

</SCRIPT>
</head>

<body topmargin="0" leftmargin="0" marginwidth="0" marginheight="0" alink="#000000" link="#000000" vlink="#000000">
<blockquote>
<DIV align="left" style="padding-left:20px; padding-top:5px">

<form action=/boaform/formSambaAccount method=POST name="samba">
<b>USB存储共享</b>
<table border=1 width="600" cellspacing=4 cellpadding=0>
  <% showSambaAccount(); %>
</table>
  <br>
  <tr>
   <td>
		<input type="button" class="btnaddup" value="添加" name="gotoaddSamba" onclick="changeListMenu();">&nbsp;&nbsp; 
		<input type="submit" class="BtnDel" value="删除" name="delSamba" onClick="return on_deleteClick(this)">
		<input type="hidden" value="/app_samba_account.asp" name="submit-url">
		<input type="hidden" name="postSecurityFlag" value="">
		&nbsp;&nbsp;
   </td>
  </tr>
  <tr>
  <br><br><br>
  <hr class="sep" size=1 noshade align=top></tr> 
</form>
</DIV>
</blockquote>
</body>

</html>