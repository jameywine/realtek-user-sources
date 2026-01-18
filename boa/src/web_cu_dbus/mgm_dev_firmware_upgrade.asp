<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<!--系统默认模板-->
<html>
<head>
<title>保存/重启</title>
<meta http-equiv=pragma content=no-cache>
<meta http-equiv=cache-control content="no-cache, must-revalidate">
<meta http-equiv=content-type content="text/html; charset=utf-8">
<meta http-equiv=content-script-type content=text/javascript>
<!--系统公共css-->
<style type=text/css>
@import url(/style/default.css);
</style>
<!--系统公共脚本-->
<script language="javascript" src="common.js"></script>
<script language="javascript" type="text/javascript">
function sendClicked()
{
    if (document.password.binary.value=="") {
        alert('选择的档案不能为空!'); //Selected file cannot be empty!
        document.password.binary.focus();
        return false;
    }

    if (!confirm('您确定要更新此软件?')) //Do you really want to upgrade the firmware?
        return false;
		
    return true;
}
</script>
</head>

<!-------------------------------------------------------------------------------------->
<!--主页代码-->
<body topmargin="0" leftmargin="0" marginwidth="0" marginheight="0" alink="#000000" link="#000000" vlink="#000000">
<blockquote>
<DIV align="left" style="padding-left:20px; padding-top:5px">
<form action=/boaform/admin/formUpload method=POST enctype="multipart/form-data" name="password">
<b>固件升级</b><br>
<br>
您可以使用本页面为设备升级一个新的软件版本。请注意，在升级过程中请不要断电，这样可能会使系统崩溃 <!--This page allows you upgrade the firmware to the newer version. Please note that do not power off the device during the upload because this make the system unbootable. -->
<br>
<table border="0" cellspacing="4" width="500">
<tr><td><font size=2>
  </font></td></tr>
<tr><td><hr size=1 noshade align=top></td></tr>
</table>
<table border="0" cellspacing="4" width="500">
<tr>
      <td><font size=2><input type="file" value="Choose File" name="binary" size=20></td>
</tr>
</table>
    <p> <input type="submit" value="升级"  onclick="return sendClicked()">&nbsp;&nbsp;
        <input type="reset" value="重置" name="reset">
    </p>
</form>

</DIV>
</blockquote>
</body>
<%addHttpNoCache();%>
</html>

