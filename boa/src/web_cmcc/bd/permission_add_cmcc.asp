<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<!--系统默认模板-->
<HTML>
<HEAD>
<TITLE>Bundle Permission</TITLE>
<META http-equiv=pragma content=no-cache>
<META http-equiv=cache-control content="no-cache, must-revalidate">
<META http-equiv=content-type content="text/html; charset=utf-8">
<META http-equiv=content-script-type content=text/javascript>
<!--系统公共css-->
<STYLE type=text/css>
@import url(/style/default.css);
</STYLE>
<!--系统公共脚本-->
<SCRIPT language="javascript" src="../common.js"></SCRIPT>
<script type="text/javascript" src="../share.js"></script>
<SCRIPT language="javascript" type="text/javascript">
function postGW( symbolicName, allPermissionEnable, select)
{
	document.permission.symbolicName.value=symbolicName;
	document.permission.allPermissionEnable.checked = allPermissionEnable;
	document.permission.select_id.value=select;	
}

function addClick(obj)
{
	obj.isclick = 1;
	postTableEncrypt(document.permission.postSecurityFlag, document.permission);
	return true;
}

function backMain()
{
	window.location.href='/bd/permission_cmcc.asp';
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

<body>
<blockquote>
<form action=/boaform/admin/formPermission method=POST name="permission">
<table>
  <tr>
      <td>Bundle Symbolic Name:</td>
      <td><input type="text" name="symbolicName" size="128" maxlength="128"></td>
  </tr>
  <tr>
      <td><input type="checkbox" name="allPermissionEnable" value=0 onChange="checkChange(this)">Enable All Permission</td>
      <td></td>
  </tr>
</table>
 <div class="child">
  <tr>
  <center>
		<input class="btnsaveup"  type="submit" value="确定" name="addPermission" onClick="return addClick(this)">&nbsp;&nbsp;
		<input class="btndeleup_2"  type="button" value="取消" name="delPermission" onclick="backMain()">&nbsp;&nbsp;
		<input type="hidden" value="/bd/permission_cmcc.asp" name="submit-url">
		<input type="hidden" value="" name="select_id">
		<input type="hidden" name="postSecurityFlag" value="">
  </center>
  </tr>
 </div>
</form>
</blockquote>
</body>

</html>
