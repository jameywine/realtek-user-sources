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
var act_idx = -1;
var day_display = new Array("星期一","星期二","星期三","星期四","星期五","星期六","星期日");
with(rules){<% initPageURL(); %>}

function on_chkclick(index)
{
	if(index < 0 || index >= rules.length)
		return;
	rules[index].select = !rules[index].select;
	act_idx = index;
}

function setValue(id,value)
{
	document.getElementById(id).value=value;
}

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
**          on document load
********************************************************************/
function on_init()
{
	sji_docinit(document, cgi);

	document.getElementById("input_div").style.display="none";
	
	if(rulelst.rows)
	{
		while(rulelst.rows.length > 1)
			rulelst.deleteRow(1);
	}

	for(var i = 0; i < rules.length; i++)
	{
		var str = "";
		var row = rulelst.insertRow(i + 1);

		row.nowrap = true;
		row.vAlign = "top";
		row.align = "center";

		var cell = row.insertCell(0);
		cell.innerHTML = rules[i].name;
		
		cell = row.insertCell(1);
		cell.innerHTML = rules[i].url;
		cell.align = "left";
		
		cell = row.insertCell(2);
		cell.innerHTML = rules[i].mac;
		
		cell = row.insertCell(3);
		

		if(rules[i].urlFilterMode == 0)
			cell.innerHTML = "黑名单";
		else
			cell.innerHTML = "白名单";

		cell = row.insertCell(4);

		for(var j = 0; j < 7; j++)
		{
			if((rules[i].weekday&(0x1<<j))!=0)
				str += day_display[j];
		}
	
		cell.innerHTML = str;
		cell = row.insertCell(5);

		cell.innerHTML = rules[i].time;
		cell = row.insertCell(6);

		if(rules[i].Enable == 1)
			cell.innerHTML = "使能";
		else
			cell.innerHTML = "禁止";
		
		cell = row.insertCell(7);
	
		cell.innerHTML = "<input type=\"radio\" name=\"act_select\" onClick=\"on_chkclick(" + i + ");\">";
	}
}

function addClick()
{
   var loc = "secu_urlfilter_add_dbus_yueme4.asp";
   var code = "window.location.href=\"" + loc + "\"";
   eval(code);
}

function modifyClick()
{
	if(act_idx == -1)
	{
		alert("请先选择要修改的规则!");
		return false;
	}

	document.getElementById("input_div").style.display="";

	document.getElementById("name").value = rules[act_idx].name;
	document.getElementById("url").value = rules[act_idx].url;
	document.getElementById("mac").value = rules[act_idx].mac;
	if(rules[act_idx].Enable == 1)
		document.form.Enable[1].checked = true;
	else
		document.form.Enable[0].checked = true;

	if(rules[act_idx].urlFilterMode == 1)
		document.form.urlFilterMode[1].checked = true;
	else
		document.form.urlFilterMode[0].checked = true;

	if((rules[act_idx].weekday&0x1)!=0)
		document.getElementById("mon").checked=true;
	if((rules[act_idx].weekday&0x2)!=0)
		document.getElementById("tue").checked=true;
	if((rules[act_idx].weekday&0x4)!=0)
		document.getElementById("wen").checked=true;
	if((rules[act_idx].weekday&0x8)!=0)
		document.getElementById("thr").checked=true;
	if((rules[act_idx].weekday&0x10)!=0)
		document.getElementById("fri").checked=true;
	if((rules[act_idx].weekday&0x20)!=0)
		document.getElementById("sat").checked=true;
	if((rules[act_idx].weekday&0x40)!=0)
		document.getElementById("sun").checked=true;

	if( rules[act_idx].endHour ||  rules[act_idx].endMin)
	{
		setValue("startHour", rules[act_idx].startHour);
		setValue("startMin", rules[act_idx].startMin);
		setValue("endHour", rules[act_idx].endHour);
		setValue("endMin", rules[act_idx].endMin);
	}
	if( rules[act_idx].SecondendHour ||  rules[act_idx].SecondendMin)
	{
		setValue("SecondstartHour", rules[act_idx].SecondstartHour);
		setValue("SecondstartMin", rules[act_idx].SecondstartMin);
		setValue("SecondendHour", rules[act_idx].SecondendHour);
		setValue("SecondendMin", rules[act_idx].SecondendMin);
	}
	if( rules[act_idx].ThirdendHour ||  rules[act_idx].ThirdendMin)
	{
		setValue("ThirdstartHour", rules[act_idx].ThirdstartHour);
		setValue("ThirdstartMin", rules[act_idx].ThirdstartMin);
		setValue("ThirdendHour", rules[act_idx].ThirdendHour);
		setValue("ThirdendMin", rules[act_idx].ThirdendMin);
	}

	return true;
}

function ModifyApply()
{
	document.getElementById("action").value="modify";
	document.getElementById("idx").value=act_idx;

	with ( document.forms[0] ) {
		if(name.length == "")
		{
			alert("名称不可为空");
			return false;
		}
		
		var surl = sji_killspace(url.value);

		if (surl.length == 0)
		{
			alert( "Url 地址不可为空");
			return false;
		}
		//if (!sji_checklen(surl.length, 1, 100))
		if (surl.length>=100)
		{
			alert( "Url 地址长度必须不超过100个字符");
			return false;
		}

		for (var i=0; i < surl.length; i++)
		{
			if (surl.charAt(i) == " ") {
				alert("无效的URL地址");
				return false;
			}
		}

		if (detectContainXSSChar("url",surl) == true)
		{
			alert("无效的URL地址");
			return false;
		}

		if (surl == "www.") {
			alert("无效的URL地址");
			return false;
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
				return false;
			}
		}

		if(!checkTimeValue("startHour", "startMin") || !checkTimeValue("endHour", "endMin"))
		{
			alert("第一时间段输入非法，请重新输入!");
			return false;
		}

		if(!checkTimeValue("SecondstartHour", "SecondstartMin") || !checkTimeValue("SecondendHour", "SecondendMin"))
		{
			alert("第二时间段输入非法，请重新输入!");
			return false;
		}

		if(!checkTimeValue("SecondstartHour", "SecondstartMin") || !checkTimeValue("SecondendHour", "SecondendMin"))
		{
			alert("第三时间段输入非法，请重新输入!");
			return false;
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
		
		setValue("day", week);
	}
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	return true;
}

function back2add()
{
	document.getElementById("idx").value=-1;
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	getObj("form").submit();
}

function on_action(act)
{
	form.action.value = act;

	if(act == "rm")
	{
		if(act_idx == -1)
		{
			alert("请先选择要删除的规则!");
			return false;
		}
		document.getElementById("idx").value=act_idx;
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
			<form id="form" action=/boaform/admin/formURL method=POST name="form">
				<b>URL过滤 -- 最多允许您添加 100条规则.</b><br><br>
				<div id="rstip" style="display:none;"><font color="red">提示：本页面的设置，需要重启路由器才能生效！</font><br></div>
				<hr align="left" class="sep" size="1" width="90%">
				<br>
				<table border="0" cellpadding="2" cellspacing="0">
					<tr>
						<td>过滤模式:</td>
						<td><input type="radio" name="FilterMode" value="off" <% checkWrite("blackMode"); %> onClick="on_action('md')" >&nbsp;&nbsp;黑名单</td>
						<td><input type="radio" name="FilterMode" value="on" <% checkWrite("whiteMode"); %> onClick="on_action('md')" >&nbsp;&nbsp;白名单</td>
					</tr>
				</table>
				<br>
				<table id="rulelst" class="flat" border="1" cellpadding="2" cellspacing="0">
					<tr align="center" class="hd">
						<td width="120px">名称</td>
						<td width="120px">URL地址</td>
						<td width="120px">MAC地址</td>
						<td width="120px">模式</td>
						<td width="120px">星期</td>
						<td width="120px">时间段</td>
						<td width="120px">规则/使能</td>
						<td width="60px">选择</td>
					</tr>
				</table>
				<br>
				<div id="input_div">
					<hr align="left" class="sep" size="1" width="90%">
						<table border="0" cellpadding="0" cellspacing="0">
						<tr>
							<td width="180">名称:</td>
							<td><input type="text" name="name" id="name"></td>
						</tr>
						<tr>
							<td width="180">URL地址:</td>		
							<td><input type="text" name="url" id="url"></td>		
						</tr>					
						<tr>						
							<td width="180">MAC地址(xx:xx:xx:xx:xx:xx):</td>				
							<td><input type="text" name="mac" id="mac"></td>		
						</tr>	
						<tr>
							<td width="180">模式:</td>
							<td><input type="radio" name="urlFilterMode" value="0"  checked>黑名单</td>
							<td><input type="radio" name="urlFilterMode" value="1">白名单</td>
						</tr>
						<tr>
							<td width="180">星期:</td>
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
						<tr>					
							<td width="180">使能/禁止:</td>			
							<td><input type="radio" name="Enable" value="0" checked>&nbsp;&nbsp;禁止</td>		
							<td><input type="radio" name="Enable" value="1" >&nbsp;&nbsp;使能</td>			
						</tr>
						<tr>
							<td  class="td2">
								<input type="submit" class="button2" value="保存" id="modify" onclick="return ModifyApply();" />
								<input name="back" type="button" id="back" value="取 消"  class="button2" onclick="back2add()"/>
							</td>
						</tr>
					</table>
				</div>
				<br>
				<hr align="left" class="sep" size="1" width="90%">
				<input type="button" class="button" name="add" onClick="addClick()" value="添加">
				<input type="button" class="button" name="modify" onClick="modifyClick()" value="修改">
				<input type="button" class="button" name="remove" onClick="on_action('rm')" value="删除">
				<input type="hidden" id="action" name="action" value="none">
				<input type="hidden" name="idx" id="idx">
				<input type="hidden" name="day" id="day" value="">
				<input type="hidden" name="submit-url" value="/secu_urlfilter_cfg_dbus_yueme4.asp" >
				<input type="hidden" name="postSecurityFlag" value="">
			</form>
		</div>
	</blockquote>
</body>
<%addHttpNoCache();%>
</html>
