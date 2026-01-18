<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<!--系统默认模板-->
<HTML>
<HEAD>
<TITLE>中国电信</TITLE>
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
var clu_enable = "<% checkWrite("cluster_manage"); %>";
function on_init()
{
	if(1==clu_enable)
	{
		document.cluster_mgmt_form.cluEnble[1].checked = true;
	}
	else
	{
		document.cluster_mgmt_form.cluEnble[0].checked = true;
	}
}
function saveChanges(obj)
{
    postTableEncrypt(document.forms[0].postSecurityFlag, document.cluster_mgmt_form);
    document.cluster_mgmt_form.submit(); 

    return true;    
}
</script>
</head>
<!-------------------------------------------------------------------------------------->
<!--主页代码-->
<body topmargin="0" leftmargin="0" marginwidth="0" marginheight="0" alink="#000000" link="#000000" vlink="#000000" onLoad="on_init();">
<blockquote>
<div align="left" style="padding-left:20px; padding-top:10px">
<form action="/boaform/formCLU" method="post" name="cluster_mgmt_form">
    <b>集群管理</b><br>
    <hr align="left" class="sep" size="1" width="90%">
	<tr>
		<th width="30%" style="font-weight: bold; font-size: 14">下发本机配置:</th>
		<td width="70%"><font size=2>
			<input type="radio" name="cluEnble" value="off">&nbsp;&nbsp;关闭
			<input type="radio" name="cluEnble" value="on">&nbsp;&nbsp;开启</font>
		</td>
	</tr>
	
    <hr align="left" class="sep" size="1" width="90%">
    <br>
        <input onclick="saveChanges();" name="cluSave" value="应用" type="button">&nbsp; &nbsp; &nbsp; &nbsp;
		<input type="hidden" name="submit-url" value="/mgm_clu_manage.asp" >
	    <input type="hidden" name="postSecurityFlag" value="">
    </br>
</form>
</div>
</blockquote>
</body>

</html>
