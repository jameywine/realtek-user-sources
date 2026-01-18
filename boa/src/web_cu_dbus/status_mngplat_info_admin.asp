<!-- add by liuxiao 2008-01-16 -->
<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<html>
<head>
<title>中国联通</title>
<meta http-equiv=pragma content=no-cache>
<meta http-equiv=cache-control content="no-cache, must-revalidate">
<meta http-equiv=content-type content="text/html; charset=utf-8">
<style type=text/css>
@import url(/style/default.css);
</style>
<script language="javascript" src="common.js"></script>
</head>
<body topmargin="0" leftmargin="0" marginwidth="0" marginheight="0" alink="#000000" link="#000000" vlink="#000000">
	<blockquote>
		<div align="left" style="padding-left:20px;"><br>
			<div align="left"><b>功能控制平台状态</b></div>
			<br>
			<table class="flat" border="1" cellpadding="1" cellspacing="1">
				<tr>
					<td class="hdb">功能控制平台地址</td>
					<td><% getInfo("MngPlatAddr"); %></td>
				</tr>
				<tr>
					<td class="hdb">功能控制平台端口</td>
					<td><% getInfo("MngPlatPort"); %></td>
				</tr>
				<tr>
					<td class="hdb">设备与功能控制平台连接状态</td>
					<td><% getInfo("MngPlatStatus"); %></td>
				</tr>
	
			</table>
		</div>
	</blockquote>
</body>
<%addHttpNoCache();%>
</html>
