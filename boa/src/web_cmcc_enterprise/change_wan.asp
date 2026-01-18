

<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<!--系统默认模板-->
<html>
<head>
<TITLE><% getInfo("gateway-title"); %></TITLE>
<meta http-equiv=pragma content=no-cache>
<meta http-equiv=cache-control content="no-cache, must-revalidate">
<meta http-equiv=content-type content="text/html; charset=utf-8">
<meta http-equiv=content-script-type content=text/javascript>
<!--系统公共css-->
<style type=text/css>
@import url(/style/default.css);
</style>
<!--系统公共脚本-->
<script language="javascript" src="common.js"></script>
<script language="javascript" type="text/javascript">

</script>
</head>

<!-------------------------------------------------------------------------------------->
<!--主页代码-->
<body topmargin="0" leftmargin="0" marginwidth="0" marginheight="0" alink="#000000" link="#000000" vlink="#000000">
	<blockquote>
		<div align="left" style="padding-left:20px; padding-top:5px">
			<form id="form" action="/boaform/admin/formWanPortChange" method="post">
				<b>WAN口配置</b>
				<br>
				<br>本页可以设置PON口或者LAN口为WAN口<br>
				<div id="rstip"><font color="red">提示: 如果WAN口被改变，设备将重启</font><br></div>
				<br>
				<br>
				WAN口配置:
				<div id="wanPort">
					<table border="0" cellpadding="0" cellspacing="0">
						<% showWanPortInfo(); %>
					</table>
					</div>
				<br>
					<input type="submit" value="应用">
					<input type="hidden" value="/change_wan.asp" name="submit-url">
				<br>
				</p>
			</form>
		</div>
	</blockquote>
</body>
<%addHttpNoCache();%>
</html>

