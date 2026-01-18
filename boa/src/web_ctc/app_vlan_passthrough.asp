<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<!--系统默认模板-->
<HTML>
<HEAD>
<TITLE>VLAN透传 配置</TITLE>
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
<SCRIPT language="javascript" type="text/javascript">

var vlanpassEn = "<% checkWrite("vlanpass"); %>";
/********************************************************************
**          on document load
********************************************************************/

function on_init()
{	
	if(1==vlanpassEn)
	{
		document.vlanpassthrough.vlanpass[1].checked = true;
	}
	else
	{
		document.vlanpassthrough.vlanpass[0].checked = true;
	}
}

function saveChanges()
{
    postTableEncrypt(document.forms[0].postSecurityFlag, document.vlanpassthrough);
    document.vlanpassthrough.submit(); 

    return true;    
}
</SCRIPT>
</HEAD>

<!-------------------------------------------------------------------------------------->
<!--主页代码-->
<body topmargin="0" leftmargin="0" marginwidth="0" marginheight="0" alink="#000000" link="#000000" vlink="#000000" onLoad="on_init();">
	<blockquote>
		<DIV align="left" style="padding-left:20px; padding-top:5px">
			<form id="form" action=/boaform/formVlanPassthrough method=POST name="vlanpassthrough">
				<b>VLAN透传 配置</b><br><br>
				这个页面允许你启用或者禁用VLAN透传功能<br><br>
			
				<hr align="left" class="sep" size="1" width="90%">				
				<table border=0 width="500" cellspacing=4 cellpadding=0>
					<tr><td width=150>VLAN 透传:</td>
						<td width=350>
						<input type="radio" name=vlanpass value=0>禁用&nbsp;&nbsp;
						<input type="radio" name=vlanpass value=1>启用</td>
				</tr></table>
				<br>
				<input type="submit" class="button" value="保存/应用" onClick="return saveChanges()"> 
				<input type="hidden" name="submit-url" value="/app_vlan_passthrough.asp">
				<input type="hidden" name="postSecurityFlag" value="">		
			</form>
		</DIV>
	</blockquote>
</body>
<%addHttpNoCache();%>
</html>
