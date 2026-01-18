<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<!--系统默认模板-->
<html>
<head>
<title>恢复出厂设置</title>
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
function on_click_button(reset,obj)
{
	document.forms[0].reset.value = reset;
	obj.isclick=1;
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	return true;
}
function CheckLoadDefault(para,obj)
{
	if(para==0)
		prmt = "确定恢复默认配置?";
	else if(para==1)
		prmt = "确定恢复出厂配置?";
		
	if(confirm(prmt)==true)
	{
		document.getElementById("action").value="LoadDefault";
		obj.isclick=1;
		on_click_button(para,this);
	}
	else
	{
		document.getElementById("action").value="Stop";
		obj.isclick=1;
		postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
		window.location.reload(true);
	}
}

</script>
</head>

<!-------------------------------------------------------------------------------------->
<!--主页代码-->
<body topmargin="0" leftmargin="0" marginwidth="0" marginheight="0" alink="#000000" link="#000000" vlink="#000000">
	<blockquote>
		<div align="left" style="padding-left:20px; padding-top:5px">
			<form id="form" action="/boaform/admin/formReboot" method="post">
				<center>
					<b>配置 -- 恢复到出厂配置</b><br>
					<br>
					将家庭网关配置恢复到出厂值。<br>
 				</center>
				<br>
				<p align="center">
					<% RestoreFactoryMode(); %>
				</p>
				<input type="hidden" value="/mgm_dev_reset_factory.asp" name="submit-url">
				<input type="hidden" value="0" name="reset">
				<input type="hidden" id="action" value="" name="action">
				<input type="hidden" name="postSecurityFlag" value="">
			</form>
		</div>
	</blockquote>
</body>
<%addHttpNoCache();%>
</html>
