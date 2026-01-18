<% SendWebHeadStr();%>
<TITLE>ELINK 同步</TITLE>
<META http-equiv=content-type content="text/html; charset=utf-8">
<script type="text/javascript" src="share.js"> </script>
<script type="text/javascript" src="common.js"> </script>
<SCRIPT language="javascript" type="text/javascript"></SCRIPT>
<SCRIPT>
var ctc_sync=<% checkWrite("ctc_elink_sync"); %>;
function LoadSetting()
{
	//document.getElementById("sync_configure").style.display="none";
	document.getElementById("sync_configure").style.display="";
	
	if(ctc_sync)
	{
		document.ctc_elink.elink_config_sync[0].checked=true;
		document.ctc_elink.elink_config_sync[1].checked=false;
	}
	else
	{
		document.ctc_elink.elink_config_sync[0].checked=false;
		document.ctc_elink.elink_config_sync[1].checked=true;
	}
}
function ctc_elink_sync_func(value)
{
	if(value ==0) //disable sync config
	{
		document.ctc_elink.elink_config_sync[0].checked=false;
	}
	else //enable sync config
	{
		document.ctc_elink.elink_config_sync[1].checked=false;
	}

}
function saveChanges(obj)
{
	obj.isclick=1;
	postTableEncrypt(document.ctc_elink.postSecurityFlag, document.ctc_elink);
	return true;
}
</SCRIPT>
</head>

<body onload="LoadSetting()">
<blockquote>
<DIV align="left" style="padding-left:20px; padding-top:5px">
<!--	<p class="intro_title">elink 配置</p>-->
	<b>ELINK 同步</b><br><br>
	<p class="intro_content">家庭终端接入中国电信智能家庭网关后将自动同步配置.</p>
	<hr align="left" class="sep" size="1" width="90%">	
</DIV>

<form action=/boaform/formElinkSync method=POST name="ctc_elink">
      <input type="hidden" value="/elink_sync.asp" name="submit-url">

<DIV align="left" style="padding-left:20px; padding-top:5px">
<table border=0 width="500" cellspacing=4 cellpadding=0>

  <tr id="sync_configure">
		<td width="30%"><font size=2><b>同步设定</b></td>
		<td width="70%"><font size=2>
		<input type="radio" name="elink_config_sync" id="sync_yes"value="1" onClick="ctc_elink_sync_func(1)">是&nbsp;&nbsp;
		<input type="radio" name="elink_config_sync" id="sync_no" value="0" onClick="ctc_elink_sync_func(0)">否
	</tr>

</table>
</DIV>
<DIV align="left" style="padding-left:20px; padding-top:5px">
      <input type="submit" value="保存" name="save" onClick="return saveChanges(this)">&nbsp;&nbsp;
      <input type="reset" value="重置" name="reset" onClick="resetClick()">
      <input type="hidden" name="postSecurityFlag" value="">
  </DIV>

</form>

<br/>
<br/>

</blockquote>
</body>

</html>

