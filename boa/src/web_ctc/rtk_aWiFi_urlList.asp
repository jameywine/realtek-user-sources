<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<!--系統默認模板-->
<HTML>
<HEAD>
<TITLE>aWiFi設置</TITLE>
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
var cgi = new Object();
var rules = new Array();
with(rules){<% rtk_showAWiFiURLTable(); %>}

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
		var cell; 
		cell = row.insertCell(j++);
		cell.innerHTML = rules[i].name;
		cell = row.insertCell(j++);
		cell.innerHTML = rules[i].url;
		cell = row.insertCell(j++);
		cell.innerHTML = "<input type=\"checkbox\" name=\"check"+i+"\" onClick=\"on_chkclick(" + i + ");\">";
		cell = row.insertCell(j++);
		cell.innerHTML = "<input type=\"button\" name=\"edit\" class=\"button\" onClick=\"addClick(" + i + ")\" value=\"編輯\">";
	}

	if(rules.length == 0)
	{
		form.remove.disabled = true;
	}
}
function addClick(act)
{
   var loc = "rtk_aWiFi_url_add.asp" +  ((act+1) ? ("?index="+ act + "&mode=1"):"?mode=0"); 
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
</SCRIPT>
</HEAD>

<!-------------------------------------------------------------------------------------->
<!--主頁代碼-->
<body topmargin="0" leftmargin="0" marginwidth="0" marginheight="0" alink="#000000" link="#000000" vlink="#000000" onLoad="on_init();">
<blockquote>
		<div align="left" style="padding-left:20px; padding-top:5px">
		<form action=/boaform/admin/rtk_formAWiFiURL method=POST name="form">
			<b>URL白名單 -- 最多可以配置 <%checkWrite("rtk_aWiFi_urlLst_maxNum"); %> 條規則.</b><br><br>
			<hr align="left" class="sep" size="1" width="90%">
			
	
			<br>
			<div id="macfilter_list" style="display:block">
			<table id="rulelst" name="whitelst" width="400px" style="display:block" border="1" cellpadding="2" cellspacing="0">
				<tr class="hd" align="center">
				  <td width="150px">標注</td>
				  <td width="200px">URL地址</td>
				  <td width="25px">移除</td>
				  <td width="25px">編輯</td>
				</tr>
			</table>
			<br>
			<hr align="left" class="sep" size="1" width="90%">
			<input type="button" name="add" class="button" onClick="addClick(-1)" value="添加">
			<input type="button" name="remove" class="button" onClick="removeClick()" value="刪除">
			</div>
			<input type="hidden" name="action" value="rm">
			<input type="hidden" name="bcdata" value="le">
			<input type="hidden" name="submit-url" value="/rtk_aWiFi_urlList.asp">
			<input type="hidden" name="postSecurityFlag" value="">
		</form>
		</div>
	</blockquote>
</body>
<%addHttpNoCache();%>
</html>

