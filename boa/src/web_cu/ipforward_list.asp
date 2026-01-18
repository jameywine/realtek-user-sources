<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<HTML>
<HEAD>
<TITLE>目的地址转发</TITLE>
<META http-equiv=pragma content=no-cache>
<META http-equiv=cache-control content="no-cache, must-revalidate">
<META http-equiv=content-type content="text/html; charset=gbk">
<META http-equiv=content-script-type content=text/javascript>
<!--系统公共css-->
<STYLE type=text/css>
<%addHttpstyle();%>
</STYLE>
<style>
input[type="text"],input[type="password"]
{ 
	height: 25px;
	line-height: 25px;
}
</style>
<SCRIPT language="javascript" src="common.js"></SCRIPT>
<script type="text/javascript" src="share.js"></script>
<SCRIPT language="javascript" type="text/javascript">
var cgi = new Object();
var rules = new Array();
with(rules){<% rteIPForwardList(); %>}

function on_chkclick(index)
{
	if(index < 0 || index >= rules.length)
		return;
	rules[index].select = !rules[index].select;
}

function refresh_rulelst()
{
	if(rulelst.rows)
	{
		while(rulelst.rows.length > 1)
			rulelst.deleteRow(1);
	}

	var list_i = 0;
	for(var i = 0; i < rules.length; i++)	
	{
		{
			var row = rulelst.insertRow(list_i + 1);
			row.nowrap = true;
			row.vAlign = "top";	
			row.align = "center";
			var cell;
			cell = row.insertCell(0);
			cell.innerHTML = rules[i].ifname;
			cell = row.insertCell(1);
			cell.innerHTML = rules[i].IPForwardList;
			cell = row.insertCell(2);
			cell.innerHTML = "<input type=\"checkbox\" onClick=\"on_chkclick(" + i + ");\">";	
			list_i++;
		}
	}
}

function on_init()
{
	sji_docinit(document, cgi);
	refresh_rulelst();
	if(rules.length == 0)
	{
		form.remove.disabled = true;
	}	
}


function addClick()
{
	var loc = "ipforward_list_add.asp";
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
function btnApply()
{
	form.action.value = 'sw';
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	form.submit();
}

function on_action(act)
{
	form.action.value = act;
	with(form)
	{
		postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
		submit();	
	}
}
</SCRIPT>
</head>

<body topmargin="0" leftmargin="0" marginwidth="0" marginheight="0" alink="#000000" link="#000000" vlink="#000000"  style="background:#000;color:#fff;" onLoad="on_init();">
<blockquote>
<form id="form" action=/boaform/admin/formIPForward method=POST name="ipForward">
	<div id="ipForward_list" align="left">	
	<table id="rulelst" width="100%" border="1" class="tblList">	
		<b>目的IP转发表</b>
		<tbody>			
			<tr>				
				<td class="table_title" align="middle" width="45%"><strong><font>连接名称</font></strong></td>	
				<td width="45%" align="center" class="table_title"><strong><font>目的IP</font></strong></td>			
				<td width="10%" align="center" class="table_title"><strong><font>删除</font></strong></td>			
			</tr>
		</tbody>
	</table>	
	<br>		
	<left>			
		<input name="add" onclick="addClick()" type="button" value="添加" class="BtnAdd">	
		<input name="remove" type="button" class="BtnDel" value="删除" onClick="removeClick()">
		<br>	
		<br>		
	</left>	
	</div>
	<p align="center">	
		<input type="hidden" name="action" value="rm">	
		<input type="hidden" name="bcdata" value="le">		
		<input type="hidden" name="submit-url" value="/ipforward_list.asp">
		<input type="hidden" name="postSecurityFlag" value="">
	</p>
</form>
</blockquote>
</body>
<%addHttpNoCache();%>
</html>
