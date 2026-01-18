<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<!--系统默认模板-->
<HTML>
<HEAD>
<TITLE>Bundle Permission</TITLE>
<META http-equiv=pragma content=no-cache>
<META http-equiv=cache-control content="no-cache, must-revalidate">
<META http-equiv=content-type content="text/html; charset=utf-8">
<META http-equiv=content-script-type content=text/javascript>
<!--系统公共脚本-->
<SCRIPT src="../jquery-3.2.1.min.js"></SCRIPT>
<SCRIPT language="javascript" src="../common.js"></SCRIPT>
<script type="text/javascript" src="../share.js"></script>
<SCRIPT language="javascript" type="text/javascript">

function postGW( symbolicName, allPermissionEnable, select)
{
	document.permission.symbolicName.value=symbolicName;
	document.permission.allPermissionEnable.checked = allPermissionEnable;
	document.permission.select_id.value=select;	
}

function postBundle( symbolicName, bundle_id, select)
{
	document.password.symbolicName.value=symbolicName;
	document.password.bundle_id.value = bundle_id;
	document.password.select_id.value=select;	
}

function changeListMenu()
{
	var i=0;
	window.location.href="/bd/permission_add_cmcc.asp";	
}

function on_deleteClick(obj)
{
	if(deleteClick() == false)
		return false;
	obj.isclick = 1;
	postTableEncrypt(document.permission.postSecurityFlag, document.permission);
	return true;
}

function sendClicked()
{			
        if (document.install.binary.value=="") {
                alert('选择的档案不能为空!'); //Selected file cannot be empty!
                document.install.binary.focus();
                return false;
        }

        if (!confirm('您确定要更新此bundle?')) //Do you really want to upgrade the firmware?
                return false;
        else{
			return true;
		}
    return true;
}

function submit_on(obj)
{
	obj.isclick = 1;
	postTableEncrypt(document.password.postSecurityFlag, document.password);
}
</SCRIPT>
</head>

<body topmargin="0" leftmargin="0" marginwidth="0" marginheight="0" alink="#000000" link="#000000" vlink="#000000">
<blockquote>
<DIV align="left" style="padding-left:20px; padding-top:5px">

<form action=/boaform/admin/formPermission method=POST name="permission">
<h2><font color="#0000FF">Permission</font></h2>
<table border=1 width="600" cellspacing=4 cellpadding=0>
  <% showPermission(); %>
</table>
  <br>
  <tr>
   <td>
		<input type="button" class="btnaddup" value="添加" name="gotoaddPermission" onclick="changeListMenu();">&nbsp;&nbsp; 
		<input type="submit" class="BtnDel" value="删除" name="delPermission" onClick="return on_deleteClick(this)">&nbsp;&nbsp; 
		<input type="hidden" value="/bd/permission_cmcc.asp" name="submit-url">&nbsp;&nbsp;
		<input type="hidden" name="postSecurityFlag" value="">
   </td>
  </tr>
  <tr>
  <br><br><br>
  <hr class="sep" size=1 noshade align=top></tr> 
</form>
<br>
</DIV>
<DIV align="left" style="padding-left:20px; padding-top:5px">
<h2><font color="#0000FF">Install Bundle</font></h2>
<form action=/boaform/admin/formBundleUpload method=POST name="password">
<table border=1 width="600" cellspacing=4 cellpadding=0>
  <% showBundles(); %>
</table>
<br>
<tr>
   <td>
		<input type="submit" class="btnsaveup" value="删除" name="delBundle" onclick="submit_on(this)">&nbsp;&nbsp;
		<input type="submit" class="btnsaveup" value="start" name="startBundle" onclick="submit_on(this)">&nbsp;&nbsp;
		<input type="submit" class="btnsaveup" value="stop" name="stopBundle" onclick="submit_on(this)">&nbsp;&nbsp;
		<input type="hidden" value="/bd/permission_cmcc.asp" name="submit-url">
		<input type="hidden" name="postSecurityFlag" value="">
		&nbsp;&nbsp;
   </td>
 </tr>
 <br>
 <hr class="sep" size=1 noshade align=top></tr> 
 <br>

  </DIV>
  
   </form>
 <DIV align="left" style="padding-left:20px; padding-top:5px">
 <form action=/boaform/admin/formBundleInstall enctype="multipart/form-data" method=POST name="install" id="install">
 <table border="0" cellspacing="4" width="500">
  <tr>
      <td><font size=2><input type="file" value="Choose File" name="binary" id="binary" size=20></td>
  </tr>
  </table>
    <p> <input type="submit" class="btnsaveup" value="Upgrade" name="send" onclick="return sendClicked()">&nbsp;&nbsp;
        <input type="reset" value="Reset" name="reset">&nbsp;&nbsp;
    </p>
<br><br>
 </form>
 </DIV>
</blockquote>
</body>
<%addHttpNoCache();%>
</html>
