<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<!--系統默認模板-->
<HTML>
<HEAD>
<TITLE>路由表</TITLE>
<META http-equiv=pragma content=no-cache>
<META http-equiv=cache-control content="no-cache, must-revalidate">
<META http-equiv=content-type content="text/html; charset=utf-8">
<META http-equiv=content-script-type content=text/javascript>
<!--系統公共css-->
<STYLE type=text/css>
@import url(/style/default.css);
</STYLE>
<!--系統公共腳本-->
<SCRIPT language="javascript" src="common.js"></SCRIPT>
<SCRIPT language="javascript" type="text/javascript">
function on_submit()
{
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	return true;
}
</SCRIPT>
</HEAD>

<body>
<blockquote>
<h2><font color="#0000FF">ipv6 路由表</font></h2>

<form action=/boaform/formIPv6RefleshRouteTbl method=POST name="formIPv6RouteTbl">
<table border='1' width="80%">
<% routeIPv6List(); %>
</table>

<input type="hidden" value="/routetbl_ipv6.asp" name="submit-url">
  <p><input type="submit" value="刷新" onClick="return on_submit()">&nbsp;&nbsp;
  <input type="button" value="關閉" name="close" onClick="javascript: window.close();"></p>
  <input type="hidden" name="postSecurityFlag" value="">
</form>
</blockquote>
</body>

</html>
