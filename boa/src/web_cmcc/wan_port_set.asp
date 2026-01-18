<TITLE>WAN网口设置</TITLE>

<META http-equiv=content-type content="text/html; charset=utf-8">

<!--系统公共脚本-->
<SCRIPT language="javascript" src="common.js"></SCRIPT>
<script type="text/javascript" src="share.js"></script>
<SCRIPT language="javascript" type="text/javascript">

var wan_port_set=<% checkWrite("wan_port_set"); %>
function LoadSetting()
{
	document.getElementById("sync_configure").style.display="";
	
	if(wan_port_set)
	{
		document.wan_port_set.wan_port_sync[0].checked=true;
		document.wan_port_set.wan_port_sync[1].checked=false;
	}
	else
	{
		document.wan_port_set.wan_port_sync[0].checked=false;
		document.wan_port_set.wan_port_sync[1].checked=true;
	}
}
function wan_port_set_func(value)
{
	if(value ==0) //disable sync config
	{
		document.wan_port_set.wan_port_sync[0].checked=false;
	}
	else //enable sync config
	{
		document.wan_port_set.wan_port_sync[1].checked=false;
	}

}

function saveChanges(obj)
{	
	obj.isclick = 1;
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	return true;
}
</SCRIPT>
</head>

<body onload="LoadSetting()">
<blockquote>

<form action=/boaform/formWanPortSet method=POST name="wan_port_set">
      <input type="hidden" value="/wan_port_set.asp" name="submit-url">

<DIV align="left" style="padding-left:20px; padding-top:5px">
<table border=0 width="500" cellspacing=4 cellpadding=0>

  <tr id="sync_configure">
		<td width="30%"><font size=2><b>WAN网口设置</b></td>
		<tr>
		</tr>
		<tr>
		</tr>
		<td width="200%"><font size=2>
		<input type="radio" name="wan_port_sync" id="sync_yes"value="1" onClick="wan_port_set_func(1)">自动选择WAN网口
		<tr>
		</tr>
		<td width="200%"><font size=2>
		<input type="radio" name="wan_port_sync" id="sync_no" value="0" onClick="wan_port_set_func(0)">固定WAN网口
	</tr>

</table>
</DIV>
<DIV align="left" style="padding-left:30px; padding-top:45px">
      <input type="submit" value="保存" name="save" onClick="return saveChanges(this)">&nbsp;&nbsp;
      <input type="hidden" name="postSecurityFlag" value="">
 </DIV>

</form>

<br/>
<br/>

</blockquote>
</body>

</html>


