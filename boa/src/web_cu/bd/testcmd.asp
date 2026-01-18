<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<!--系统默认模板-->
<html>
<head>
<title>For test presetting</title>
<meta http-equiv=pragma content=no-cache>
<meta http-equiv=cache-control content="no-cache, must-revalidate">
<meta http-equiv=content-type content="text/html; charset=utf-8">
<meta http-equiv=content-script-type content=text/javascript>
<!--系统公共css-->
<style type=text/css>
@import url(/style/default.css);
</style>
<!--系统公共脚本-->
<script language="javascript" src="/common.js"></script>
<script language="javascript" type="text/javascript">

function Apply_action(para)
{
	document.getElementById("action").value = para;
	window.location.reload(true);
}

</script>
</head>

<!-------------------------------------------------------------------------------------->
<!--主页代码-->
<body topmargin="0" leftmargin="0" marginwidth="0" marginheight="0" alink="#000000" link="#000000" vlink="#000000" style="background:#000;color:#fff;">
	<blockquote>
		<div align="left" style="padding-left:20px; padding-top:5px">
			<form id="form" action="/boaform/formTestCMD" method="post">
				<p>&nbsp;</p>
				<p align="left">
					<button class="btnsaveup" type="submit" onClick="Apply_action(0)" style="width:350px;">IPv4路由转发吞吐量(关)</button>
					<td></td><button class="btnsaveup" type="submit" onClick="Apply_action(1)" style="width:350px;">IPv4路由转发吞吐量(开)</button>
				</p>
				<p align="left">
					<button class="btnsaveup" type=	"submit"  onClick="Apply_action(2)" style="width:350px;">IPv4 NAPT转发吞吐量(关)</button>
					<td></td><button class="btnsaveup" type=	"submit"  onClick="Apply_action(3)" style="width:350px;">IPv4 NAPT转发吞吐量(开)</button>
				</p>
				<p align="left">
					<button class="btnsaveup" type="submit" onClick="Apply_action(4)" style="width:350px;">功耗(关)</button>
					<td></td><button class="btnsaveup" type="submit" onClick="Apply_action(5)" style="width:350px;">功耗(开)</button>
				</p>
				<p align="left">
					<button class="btnsaveup" type="submit"  onClick="Apply_action(6)" style="width:350px;">多API接口调用场景下的NAT转发吞吐量(关)</button>
					<button class="btnsaveup" type="submit"  onClick="Apply_action(7)" style="width:350px;">多API接口调用场景下的NAT转发吞吐量(开)</button>
				</p>
				<p align="left">
					<button class="btnsaveup" type="submit" onClick="Apply_action(8)" style="width:350px;">长时间稳定运行(关)</button>
					<td></td><button class="btnsaveup" type="submit" onClick="Apply_action(9)" style="width:350px;">长时间稳定运行(开)</button>
				</p>
				<p align="left">
					<button class="btnsaveup" type="submit"  onClick="Apply_action(10)" style="width:350px;">数据流信息获取(关)</button>
					<td></td><button class="btnsaveup" type="submit"  onClick="Apply_action(11)" style="width:350px;">数据流信息获取(开)</button>
				</p>
				<p align="left">
					<button class="btnsaveup" type="submit"  onClick="Apply_action(12)" style="width:350px;">HTTP报文信息获取(关)</button>
					<td></td><button class="btnsaveup" type="submit"  onClick="Apply_action(13)" style="width:350px;">HTTP报文信息获取(开)</button>
				</p>
				<p align="left">
					<button class="btnsaveup" type="submit"  onClick="Apply_action(14)" style="width:350px;">IPv6路由转发吞吐量(关)</button>
					<td></td><button class="btnsaveup" type="submit"  onClick="Apply_action(15)" style="width:350px;">IPv6路由转发吞吐量(开)</button>
				</p>
				<p align="left">
					<button class="btnsaveup" type="submit"  onClick="Apply_action(16)" style="width:350px;">wifi 吞吐量</button>
				</p>
				<input type="hidden" value="/bd/testcmd.asp" name="submit-url">
				<input type="hidden" id="action" value="" name="action">
			</form>
		</div>
	</blockquote>
</body>
<%addHttpNoCache();%>
</html>
