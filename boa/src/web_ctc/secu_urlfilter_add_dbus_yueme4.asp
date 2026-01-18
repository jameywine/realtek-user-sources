<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<!--系统默认模板-->
<HTML>
<HEAD>
<TITLE>URL访问设置</TITLE>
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
with(rules){<% initPageURL(); %>}

function checkTimeValue(id1,id2)
{
	var hour = document.getElementById(id1).value;
	var minute = document.getElementById(id2).value;
	if((hour != "") && (!isNumber(hour)) || hour<0 || hour>23)
	{
		getObj(id1).focus();
		return false;
	}

	if((minute != "") && (!isNumber(minute)) || minute<0 || minute>59)
	{
		getObj(id2).focus();
		return false;
	}
	
	return true;	
}


/********************************************************************
**          on document submit
********************************************************************/
function btnApply()
{
	with ( document.forms[0] ) {
		if(name.length == "")
		{
			alert("名称不可为空");
			return;
		}
		
		var surl = sji_killspace(url.value);

		if (surl.length == 0)
		{
			alert( "Url 地址不可为空");
			return;
		}
		//if (!sji_checklen(surl.length, 1, 100))
		if (surl.length>=100)
		{
			alert( "Url 地址长度必须不超过100个字符");
			return;
		}

		for (var i=0; i < surl.length; i++)
		{
			if (surl.charAt(i) == " ") {
				alert("无效的URL地址");
				return;
			}
		}

		if (surl == "www.") {
			alert("无效的URL地址");
			return;
		}
		/*if(!sji_checkurl(surl))
		{
			alert("无效的URL地址");
			return;
		}*/

		if (detectContainXSSChar("url",surl) == true)
		{
			alert("无效的URL地址");
			return;
		}

		for(var i = 0; i < rules.length; i++)
		{
			if(rules[i].url == surl)
			{
				alert( "该规则已存在");
				return;
			}
		}

		url.value = surl;
		var urlFilterMacList = mac.value.split(",");
		for (var i = 0; i < urlFilterMacList.length; i++)
		{
			if(urlFilterMacList[i]!="" && !sji_checkmac2(urlFilterMacList[i]))
			{
				mac.value ="";
				mac.focus();
				alert("MAC地址输入非法，请重新输入！");
				return;
			}
		}	

		if(!checkTimeValue("startHour", "startMin") || !checkTimeValue("endHour", "endMin"))
		{
			alert("第一时间段输入非法，请重新输入!");
			return;
		}

		if(!checkTimeValue("SecondstartHour", "SecondstartMin") || !checkTimeValue("SecondendHour", "SecondendMin"))
		{
			alert("第二时间段输入非法，请重新输入!");
			return;
		}

		if(!checkTimeValue("SecondstartHour", "SecondstartMin") || !checkTimeValue("SecondendHour", "SecondendMin"))
		{
			alert("第三时间段输入非法，请重新输入!");
			return;
		}

		var week = 0;
		if(document.getElementById("mon").checked)
			week += 0x1;
		if(document.getElementById("tue").checked)
			week += 0x2;
		if(document.getElementById("wen").checked)
			week += 0x4;
		if(document.getElementById("thr").checked)
			week += 0x8;
		if(document.getElementById("fri").checked)
			week += 0x10;
		if(document.getElementById("sat").checked)
			week += 0x20;
		if(document.getElementById("sun").checked)
			week += 0x40;

		document.getElementById("day").value=week;
		postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);

		submit();
	}
}
</SCRIPT>
</HEAD>

<!-------------------------------------------------------------------------------------->
<!--主页代码-->
<body topmargin="0" leftmargin="0" marginwidth="0" marginheight="0" alink="#000000" link="#000000" vlink="#000000">
	<blockquote>
		<DIV align="left" style="padding-left:20px; padding-top:5px">
			<form id="form" action=/boaform/admin/formURL method=POST name="form">
				<div align="left">
					<b>添加URL过滤规则</b>
					<br><br>
					添加规则时请正确输入URL地址，该规则将在点击“保存”按钮后生效.
					<br><br>
					<hr align="left" class="sep" size="1" width="90%">
					<table border="0" cellpadding="0" cellspacing="0">
						<tr nowrap>
							<td width="180">名称:</td>
							<td><input type="text" name="name"></td>
						</tr>
						<tr nowrap>
							<td width="180">URL地址:</td>
							<td><input type="text" name="url"></td>
						</tr>
						<tr nowrap>
							<td width="180">MAC地址(xx:xx:xx:xx:xx:xx):</td>
							<td><input type="text" name="mac"></td>
						</tr>
						<tr nowrap>
						<td>模式:</td>
						<td><input type="radio" name="urlFilterMode" value="0" onClick="on_mode();" checked>黑名单</td>
						<td><input type="radio" name="urlFilterMode" value="1" onClick="on_mode();">白名单</td>
						</tr>
						<tr nowrap>
							<td width="120">星期:</td>
							<td>
								<input type="checkbox" id="mon" name="mon" value="1" />星期一
								<input type="checkbox" id="tue" name="tue" value="2" />星期二
								<input type="checkbox" id="wen" name="wen" value="3" />星期三
								<input type="checkbox" id="thr" name="thr" value="4" />星期四
								<input type="checkbox" id="fri" name="fri" value="5" />星期五
								<input type="checkbox" id="sat" name="sat" value="6" />星期六
								<input type="checkbox" id="sun" name="sun" value="7" />星期日
							</td>
						</tr>
						<tr>
							<td>第一时间段:</td>
							<td>
							<input name="startHour" id="startHour" type="text"  size="2" maxlength="2" /> :
							<input name="startMin" id="startMin" type="text"  size="2" maxlength="2" /> -
							<input name="endHour" id="endHour" type="text"  size="2" maxlength="2" /> :
							<input name="endMin" id="endMin" type="text"  size="2" maxlength="2" />
							</td>
						</tr>
						<tr>
							<td>第二时间段:</td>
							<td>
							<input name="SecondstartHour" id="SecondstartHour" type="text"  size="2" maxlength="2" /> :
							<input name="SecondstartMin" id="SecondstartMin" type="text"  size="2" maxlength="2" /> -
							<input name="SecondendHour" id="SecondendHour" type="text"  size="2" maxlength="2" /> :
							<input name="SecondendMin" id="SecondendMin" type="text"  size="2" maxlength="2" />
							</td>
						</tr>
						<tr>
							<td>第三时间段:</td>
							<td>
							<input name="ThirdstartHour" id="ThirdstartHour" type="text"  size="2" maxlength="2" /> :
							<input name="ThirdstartMin" id="ThirdstartMin" type="text"  size="2" maxlength="2" /> -
							<input name="ThirdendHour" id="ThirdendHour" type="text"  size="2" maxlength="2" /> :
							<input name="ThirdendMin" id="ThirdendMin" type="text"  size="2" maxlength="2" />
							</td>
						</tr>
						<tr nowrap>
							<td width="180">使能/禁止:</td>
							<td><input type="radio" name="Enable" value="0" checked>&nbsp;&nbsp;禁止</td>
							<td><input type="radio" name="Enable" value="1" >&nbsp;&nbsp;使能</td>
						</tr>
					</table>
				</div>
				<hr align="left" class="sep" size="1" width="90%">
				<input type="button" class="button" value="保存" name="save" onClick="btnApply()">
				<input type="hidden" id="action" name="action" value="ad">
				<input type="hidden" name="submit-url" value="/secu_urlfilter_cfg_dbus_yueme4.asp">
				<input type="hidden" name="day" id="day" value="">
				<input type="hidden" name="postSecurityFlag" value="">
			</form>
		</div>
	</blockquote>
</body>
<%addHttpNoCache();%>
</html>
