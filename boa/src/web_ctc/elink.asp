<% SendWebHeadStr();%>
<TITLE>Elink 设置</TITLE>
<META http-equiv=content-type content="text/html; charset=utf-8">
<script type="text/javascript" src="share.js"> </script>
<script type="text/javascript" src="common.js"> </script>
<SCRIPT>
var elink_enable_mib=<% checkWrite("elink_enable"); %>
var elink_sync_mib=<% checkWrite("elink_sync"); %>
var elink_sdk_support=<% checkWrite("elink_cloud_sdk"); %>
function LoadSetting()
{
	if(elink_enable_mib)
	{
		document.elink.elink_enable[0].checked=true;
		document.elink.elink_enable[1].checked=false;
	}
	else
	{
		document.elink.elink_enable[0].checked=false;
		document.elink.elink_enable[1].checked=true;
		document.getElementById("sync_configure").style.display="none";
	}
	if(elink_sync_mib)
	{
		document.elink.elink_sync[0].checked=true;
		document.elink.elink_sync[1].checked=false;
	}
	else
	{
		document.elink.elink_sync[0].checked=false;
		document.elink.elink_sync[1].checked=true;
	}

	if(elink_sdk_support)
		document.getElementById("elinksdk").style.display="";
	else
		document.getElementById("elinksdk").style.display="none";

}
function elink_sync_func(value)
{
	if(value ==0) //disable sync config
	{
		document.elink.elink_sync[0].checked=false;
	}
	else //enable sync config
	{
		document.elink.elink_sync[1].checked=false;
	}

}
function elink_configure(value)
{
	if(value == 0) //disable elink
	{
		document.elink.elink_enable[0].checked=false;
		document.getElementById("sync_configure").style.display="none";
	}
	else	//enable elink
	{
		document.elink.elink_enable[0].checked=true;
		document.getElementById("sync_configure").style.display="";
	}

}
function saveChanges(obj)
{
	obj.isclick=1;
	postTableEncrypt(document.elink.postSecurityFlag, document.elink);
	return true;
}
function getFileType(str)
{
	if(str.value == "")
		return;
	var name = str.split(".");
	var type = name[name.length-1];
	return type;
}
function sendClicked(F)
{
  if(document.upload.binary.value == ""){
      	document.upload.binary.focus();
  	alert(upload_send_file_empty);
  	return false;
  }
  var fileType = getFileType(document.upload.binary.value);
  if(fileType != "tar"){      	
  	document.upload.binary.focus();
  	alert(upload_invalid_format);
  	return false;
  }
  F.submit();
}
</SCRIPT>
</head>

<body onload="LoadSetting()">
<blockquote>
<DIV align="left" style="padding-left:20px; padding-top:5px">
<!--	<p class="intro_title">elink 配置</p>-->
	<b>elink 配置</b><br><br>
	<p class="intro_content">启用elink，家庭终端将自配置接入中国电信智能家庭网关.</p>
	<hr align="left" class="sep" size="1" width="90%">	
</DIV>

<form action=/boaform/formElinkSetup method=POST name="elink">
      <input type="hidden" value="/elink.asp" name="submit-url">

<DIV align="left" style="padding-left:20px; padding-top:5px">
<table border=0 width="500" cellspacing=4 cellpadding=0>

  <tr>
      <td width="30%"><font size=2><b>elink:</b></td>
      <td width="70%"><font size=2>
      <input type="radio" name="elink_enable" value="1" onClick="elink_configure(1)">启用&nbsp;&nbsp;
      <input type="radio" name="elink_enable" value="0" onClick="elink_configure(0)">禁用
      </td>
  </tr>
  <tr id="sync_configure">
		<td width="30%"><font size=2><b>同步配置</b></td>
		<td width="70%"><font size=2>
		<input type="radio" name="elink_sync" id="sync_yes"value="1" onClick="elink_sync_func(1)">是&nbsp;&nbsp;
		<input type="radio" name="elink_sync" id="sync_no" value="0" onClick="elink_sync_func(0)">否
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

<form id="elinksdk" method="post" action="boaform/formElinkSDKUpload" enctype="multipart/form-data" name="upload">

<DIV align="left" style="padding-left:20px; padding-top:5px">
<b>elink云客户端升级</b><br>
<hr align="left" class="sep" size="1" width="90%">	
</DIV>


<DIV align="left" style="padding-left:20px; padding-top:5px">
<table border="0" cellspacing="4" width="500">
	<tr>
    	<td width="40%"><font size=2><b>elink云客户端固件版本:</b>&nbsp;&nbsp;&nbsp;&nbsp;</td>
        <td width="60%"><font size=2><%checkWrite("elinksdkVersion"); %></td>
	</tr>
  	<tr>
      	<td width="20%"><font size=2><b>选择文件:</b>&nbsp;&nbsp;&nbsp;&nbsp;</td>
      	<td width="80%"><font size=2><input class="inner_btn" type="file" name="binary"  size=20></td>
  	</tr>
</table>
</DIV>

 <DIV align="left" style="padding-left:20px; padding-top:5px">
<p> <input onclick=sendClicked(this.form) type=button value="上传" name="send">&nbsp;&nbsp;  
    <script>document.upload.send.value = upload_send;</script>

	<input type="hidden" value="/elink.asp" name="submit-url">

</p>
 </DIV>

</form>

</blockquote>
</body>

</html>

