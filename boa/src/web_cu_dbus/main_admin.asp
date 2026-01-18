<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<HTML>
<HEAD>
<TITLE>Unicom</TITLE>
<META http-equiv=pragma content=no-cache>
<META http-equiv=cache-control content="no-cache, must-revalidate">
<META http-equiv=content-type content="text/html; charset=utf-8">
<META http-equiv=content-script-type content=text/javascript>
<style type=text/css>
@import url(/style/default.css);
</style>
<style>
input,button,select,textarea{outline:none}
.test input{
    width: 95px;
    height: 290px;
    background: 0 none;
    position: absolute;
    top: 15px;
	outline:none;
	vertical-align: top;
	display: inline-block;
	cursor: pointer;
	left: -27px;
	font-size: 15px;
	color: #fff;
}
</style>
<script language="javascript" type="text/javascript">
//add timeout function 
var timeout = 300000;	/* 5 min */
var timeoutTimer;

timeoutTimer = setTimeout(timeoutFunc, timeout);

function timeoutFunc()
{
	document.forms[0].submit();
}

function resetTimeoutFunc()
{
	clearTimeout(timeoutTimer);
	timeoutTimer = setTimeout(timeoutFunc, timeout);
}
</script>
</head>
<body>
<div class="Unicom_bg">
	<div class="logo_cu">
		<img src="../image/logo_cu.png" alt="中国联通">
	</div>
	<div class="main">
		<table style="width:700px; height:90%; margin:0 auto; text-align:center;">
			<tr>
				<td>
				<a class="mian1" href="top_cmcc.asp">
					<p>状态</p>
				</a>
				</td>
				<td>
				<a class="mian2" href="top_cmcc.asp?index=1">
					<p>网络</p>
				</a>
				</td>
				<td>
				<a class="mian3" href="top_cmcc.asp?index=2">
					<p>安全</p>
				</a>
				</td>
				<td>
				<a class="mian4" href="top_cmcc.asp?index=3">
					<p>应用</p>
				</a>
				</td>
				<td>
				<a class="mian5" href="top_cmcc.asp?index=4">
					<p>管理</p>
				</a>
				</td>
				<td>
				<a class="mian6" href="top_cmcc.asp?index=5">
					<p>诊断</p>
				</a>
				</td>
				<td>
				<a class="mian7" href="top_cmcc.asp?index=6">
					<p>帮助</p>
				</a>
				</td>
				<td>
				<a class="mian8" style="cursor: pointer;">
					<form action=/boaform/admin/formLogout method="POST" target="_top">	
						<p class="test"><input  type="submit" value="退出"></p>
					</form>
				</a>
				</td>
			</tr>
		</table>
	</div>
	<div class="logo_footer"> 
		<p class="site">网上营业厅 www.10010.com  &nbsp;&nbsp; 客服热线10010  &nbsp;&nbsp; 充值专线10011</p>
		<img class="logo_right" src="../image/bottom.png" alt="智慧沃家">
	</div>
</div>
</body>
</html>