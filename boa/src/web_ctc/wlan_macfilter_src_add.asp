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
var cgi = new Object();
var rules = new Array();
with(rules){<% WlanMacFilterList(); %>}
var mode = sji_queryparam("mode");
var index = mode ? sji_queryparam("index"):-1;


/********************************************************************
**          on document apply
********************************************************************/
function on_init()
{
	sji_docinit(document, cgi);
	document.getElementById('wlanIdx').value = cgi.ssid_idx;
	if(mode == 1)//edit mode
	{
		if(cgi.WlanMacFilterMode != 0){
			form.comment.value = rules[index].comment;	
			form.macAddr.value = rules[index].macAddr;
		}
	}
}

// 检查字符串，只能包含数字，字符及下划线
function checkstr(str)
{
	var ch="";
	if(typeof str != "string") return 0;
	for(var i =0;i< str.length; i++) {
		ch = str.charAt(i);
		if(!(ch =="_"||(ch<="9"&&ch>="0")||(ch<="z"&&ch>="a")||(ch<="Z"&&ch>="A"))) return 0;
	}
	return 1;
}
function btnApply()
{
	
	if(mode == 1)
	{
		form.action.value = "up";
		form.index.value = index;
	}
	else
	{
		form.action.value = "ad";
	}
	if(form.macAddr.value == "")
	{
		alert("mac 地址不能为空！");
		return false;
	}
	if(form.macAddr.value.substring(1,2)=="f" || form.macAddr.value.substring(1,2)=="d" || form.macAddr.value.substring(1,2)=="b" || (1 & parseInt(form.macAddr.value.substring(1,2))))
	{
		alert("mac 地址不能为组播或广播地址");
		return false;
	}
	if(!sji_checkmac(form.macAddr.value))
	{
		alert("mac 地址错误！");
		return false;
	}
/*
	if(form.comment.value == ""||!checkstr(form.comment.value))
	{
		alert("局域网设备名不符！");
		return false;
	}
	if((form.blocktimes != undefined) &&(form.blocktimes.value == ""||isNaN(form.blocktimes.value)||parseInt(form.blocktimes.value)<0||parseInt(form.blocktimes.value)>4294967295 ))
	{
		alert("拦截次数不符！");
		return false;
	}
*/
	for(var i = 0; i < rules.length; i++)
	{
		if((rules[i].macAddr.toLowerCase() == form.macAddr.value.toLowerCase())&&(index!=i))
		{
			alert( "MAC地址已存在");//alert("That rule already exists");
			return false;
		}
	}
	for(var i = 0; i < rules.length; i++)
	{
		if((rules[i].comment.toLowerCase() == form.comment.value.toLowerCase())&&(mode!=1 || index!=i))
		{
			alert( "局域网设备名已存在");//alert("That rule already exists");
			return false;
		}
	}
	if(cgi.WlanMacFilterMode != undefined){	
		if(cgi.WlanMacFilterMode == 1)
				if(!confirm("现在是白名单模式, 你确定要添加MAC地址吗?"))
					return false;
		if(cgi.WlanMacFilterMode == 2)
 			if(!confirm("现在是黑名单模式, 你确定要添加MAC地址吗?"))
				return false;
	}
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	form.submit();
}
</SCRIPT>
</HEAD>

<!-------------------------------------------------------------------------------------->
<!--主页代码-->
<body topmargin="0" leftmargin="0" marginwidth="0" marginheight="0" alink="#000000" link="#000000" vlink="#000000" onLoad="on_init();">
  <blockquote>
	<DIV align="left" style="padding-left:20px; padding-top:5px">
		<form id="form" action=/boaform/admin/formWlanMacFilter method=POST name="form">
			<b>添加WLAN MAC址过滤规则</b><br><br><br>
			<!--本页将添加需过滤的已连接路由器的指定局域网设备的MAC地址。<br>
			在"局域网设备名"一栏中输入需限制的局域网设备名，在"MAC地址"一栏输入该设备的MAC地址。<br>
			进入命令窗口输入命令"ipconfig /all"来查看基于PC的MAC地址。<br> -->
			<hr align="left" class="sep" size="1" width="90%">
			<table id="table" border="0" cellpadding="0" cellspacing="0">
			</table>
			<table border="0" cellpadding="0" cellspacing="0">
				<tr>
					<td width="100">局域网设备名&nbsp;</td>
					<td><input type="text" name="comment" size="18"></td>
				</tr>
				<tr>
					<td width="100">MAC地址&nbsp;</td>
					<td><input type="text" name="macAddr" size="18"></td>
					<td>(xx-xx-xx-xx-xx-xx)</td>
				</tr>
			</table> 
			<hr align="left" class="sep" size="1" width="90%">
			<input type="button" class="button" value="保存/应用" onClick="btnApply()">
			<input type="hidden" id="wlanIdx" name="WlanSSIDIdx" value="">
			<input type="hidden" name="action" value="ad">
			<input type="hidden" name="index" value="0">
			<input type="hidden" name="submit-url" value="/wlan_macfilter_src.asp">
			<input type="hidden" name="postSecurityFlag" value="">
		</form>
	</div>
  </blockquote>
</body>
<%addHttpNoCache();%></html>

