<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<!--系统默认模板-->
<HTML>
<HEAD>
<TITLE>广域网访问设置</TITLE>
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

/********************************************************************
**          on document load
********************************************************************/
var cgi = new Object();
//<%initPageDos();%>

function on_init()
{
	sji_docinit(document, cgi);
}

function on_submit(obj)
{
	obj.isclick=1;
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	return true;
}

</SCRIPT>
</HEAD>

<!-------------------------------------------------------------------------------------->
<!--主页代码-->
<body topmargin="0" leftmargin="0" marginwidth="0" marginheight="0" alink="#000000" link="#000000" vlink="#000000" onLoad="on_init();">
	<blockquote>
		<DIV align="left" style="padding-left:20px; padding-top:5px">
			<form id="form" action=/boaform/admin/formDos method=POST name="form">
				<hr align="left" class="sep" size="1" width="90%">
				<table width="341" border="0" cellspacing="1" cellpadding="3">
					<tr>
						<td> 攻击保护设置: 启用
						<INPUT id="is_dosEnble" type="checkbox" name="dosEnble" <% checkWrite("is_dosEnble"); %> ></td>
					</tr>
					<% checkWrite("portScan_start"); %>
					<tr>
						<td> 端口扫描保护: 启用
						<INPUT id="is_portScanEnble" type="checkbox" name="portScanEnble" <% checkWrite("is_portScanEnble"); %> ></td>
					</tr>
					<% checkWrite("portScan_end"); %>
				</table>
				<hr align="left" class="sep" size="1" width="90%">
				<input type="submit" class="btnsaveup" value="确定" name="apply" onClick="on_submit(this)">
		        &nbsp;&nbsp;
		        <input type="reset" class="BtnCnl" value="取消">
				<input type="hidden" name="submit-url" value="">
				<input type="hidden" name="postSecurityFlag" value="">
			</form>
		</div>
	</blockquote>
</body>
<%addHttpNoCache();%>
</html>
