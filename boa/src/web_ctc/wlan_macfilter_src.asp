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
var mode;
var ssid_idx;
var cgi = new Object();
var rules = new Array();
with(rules){<% WlanMacFilterList(); %>}

function on_chkclick(index)
{
	if(index < 0 || index >= rules.length)
		return;
	rules[index].select = !rules[index].select;
}
/********************************************************************
**          on document load
********************************************************************/
function on_init()
{
	sji_docinit(document, cgi);
	mode = cgi.WlanMacFilterMode;
	ssid_idx = cgi.ssid_idx;

	document.getElementById('wlanIdx').value = cgi.ssid_idx;

	if(cgi.ssid_idx != 0 && cgi.ssid_idx != 4)
	{
		form.add.disabled = true;
		form.remove.disabled = true;
		form.removeAll.disabled = true;

		form.WlanMacFilterMode[0].disabled = true;
		form.WlanMacFilterMode[1].disabled = true;
		form.WlanMacFilterMode[2].disabled = true;
	}
	
	if(cgi.WlanMacFilterMode == 0)
	{
		form.WlanMacFilterMode[0].checked = true;
		form.add.disabled = true;
		form.remove.disabled = true;
		form.removeAll.disabled = true;
		document.getElementById("wlan_macfilter_list").style.display="none";	
	}
	else if(cgi.WlanMacFilterMode == 1){//white
		form.WlanMacFilterMode[1].checked = true;
	}
	else if(cgi.WlanMacFilterMode == 2){ // black
		form.WlanMacFilterMode[2].checked = true;
	}


	if(rulelst.rows)
	{
		while(rulelst.rows.length > 1)
			rulelst.deleteRow(1);
	}

	for(var i = 0; i < rules.length; i++)
	{
		var row = rulelst.insertRow(i + 1);
		var j = 0;
		row.nowrap = true;
		row.vAlign = "top";
		row.align = "center"

		var cell; // = row.insertCell(0);
		cell = row.insertCell(j++);
		cell.innerHTML = rules[i].comment;
		cell = row.insertCell(j++);
		cell.innerHTML = rules[i].macAddr;
		cell = row.insertCell(j++);
		cell.innerHTML = "<input type=\"checkbox\" name=\"check"+i+"\" onClick=\"on_chkclick(" + i + ");\">";
	}

	if(rules.length == 0)
	{
		form.remove.disabled = true;
		form.removeAll.disabled = true;
	}
}

function addClick(act)
{
   var loc = "wlan_macfilter_src_add.asp" + ((act+1) ? ("?index="+ act + "&mode=1"):"?mode=0");    
   var code = "window.location.href=\"" + loc + "\"";
   eval(code);
}

function removeClick()
{
	with ( document.forms[0] )
	{
		form.bcdata.value = sji_encode(rules, "select");
		postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
		submit();
	}
}

function removeAllClick(act)
{
	form.action.value = act;
	if(act == "rmall")
	{
		confirm("是否要删除所有无线MAC地址过滤?");
	}
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	with(form)
	{
		submit();
	}
}

function on_action(act)
{
	form.action.value = act;
	if(cgi.WlanMacFilterMode != undefined){
		var tmp;
		if(form.WlanMacFilterMode.value == "off")
			if(!confirm("是否要关掉无线MAC地址过滤?")){
			form.WlanMacFilterMode[mode].checked = true;
			return false;
		}		
		if(form.WlanMacFilterMode.value == "white")
			if(!confirm("是否要切换到白名单?")){
			form.WlanMacFilterMode[mode].checked = true;
			return false;
		}
		if(form.WlanMacFilterMode.value == "black")
			if(!confirm("是否要切换到黑名单?")){
			form.WlanMacFilterMode[mode].checked = true;
			return false;
		}
	}
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);

	with(form)
	{
		submit();
	}
}

function update_ac_ssid_info()
{
	var ssid_idx_now = document.getElementById('wlanIdx');
	document.getElementById('wlanIdx').value=ssid_idx_now.value;

	if(!confirm("是否要切换SSID?")){
		document.getElementById('wlanIdx').value=ssid_idx;
		return false;
	}

	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	
	with(form)
	{
		submit();
	}
}

</SCRIPT>
</HEAD>

<!-------------------------------------------------------------------------------------->
<!--主页代码-->
<body topmargin="0" leftmargin="0" marginwidth="0" marginheight="0" alink="#000000" link="#000000" vlink="#000000" onLoad="on_init();">
	<blockquote>
		<DIV align="left" style="padding-left:20px; padding-top:5px">
		<form id="form" action=/boaform/admin/formWlanMacFilter method=POST name="form">
			<b>MAC地址过滤 -- 最多可以配置 32 条规则.</b><br>
			<hr align="left" class="sep" size="1" width="90%">
			<table id="wlanfiltermode" border="0" cellpadding="2" cellspacing="0">
			<table border="0" cellpadding="4" cellspacing="0"  width="400">
				<tr>
					<td width="45%">SSID 索引:</td>
					<td colspan="2"><select style="width: 180px" id="wlanIdx" name="WlanSSIDIdx" onchange="update_ac_ssid_info();">
						<% checkWrite("wlanSSIDidx"); %>
					</select></td>
				</tr>
			</table>
				<tr>
					<td>MAC地址过滤:</td>
					<td><input type="radio" name="WlanMacFilterMode" value="off" onClick="on_action('sw')">&nbsp;&nbsp;禁用</td>
					<td><input type="radio" name="WlanMacFilterMode" value="white" onClick="on_action('sw')">&nbsp;&nbsp;白名单</td>
					<td><input type="radio" name="WlanMacFilterMode" value="black" onClick="on_action('sw')">&nbsp;&nbsp;黑名单</td>				
				</tr>
			</table>
			<br>
			<div id="wlan_macfilter_list" style="display:block">
			<table id="rulelst" name="AclList" width="393px" style="display:block" border="1" cellpadding="2" cellspacing="0">
			   <tr class="hd" align="center">
				  <td width="150px">局域网设备名</td>
				  <td width="200px">MAC地址</td>
				  <td width="25px">移除</td>
			   </tr>
			</table>
			<br>
			<hr align="left" class="sep" size="1" width="90%">
			<input type="hidden" id="wlanIdx" name="WlanSSIDIdx" value="">
			<input type="button" name="add" class="button" onClick="addClick(-1)" value="添加">
			<input type="button" name="remove" class="button" onClick="removeClick()" value="删除">
			<input type="button" name="removeAll" class="button" onClick="removeAllClick('rmall')" value="删除全部">
			</div>
			<input type="hidden" name="action" value="rm">
			<input type="hidden" name="bcdata" value="le">
			<input type="hidden" name="submit-url" value="/wlan_macfilter_src.asp">
			<input type="hidden" name="postSecurityFlag" value="">
		</form>
		</div>
	</blockquote>
</body>
<%addHttpNoCache();%>
</html>
