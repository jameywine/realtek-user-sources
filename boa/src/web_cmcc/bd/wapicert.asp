<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<html>
<!-- Copyright (c) Realtek Semiconductor Corp., 2003. All Rights Reserved. -->
<head>
<meta http-equiv="Content-Type" content="text/html" charset="utf-8">
<style type=text/css>
@import url(/style/default.css);
</style>
<title>Get Wapi Cert</title>
<!--系统公共脚本-->
<SCRIPT language="javascript" src="../common.js"></SCRIPT>
<script type="text/javascript" src="../share.js"></script>
<script language="javascript" type="text/javascript">
function on_submit_AsCert(obj)
{
	obj.isclick = 1;
	postTableEncrypt(document.saveWAPIASCert.postSecurityFlag, document.saveWAPIASCert);
}

function on_submit_UserCert(obj)
{
	obj.isclick = 1;
	postTableEncrypt(document.saveWAPIUserCert.postSecurityFlag, document.saveWAPIUserCert);
}

</script>

</head>
<body>
<blockquote>
  <br>
  <table border="0" cellspacing="4" width="500">
  <form action=/boaform/formSaveWapiCert method=POST name="saveWAPIASCert">
  <tr>
    <td width="40%"><b>Get As Cert:</b></td>
    <td width="30%">
      <input class="btnsaveup" type="submit" value="As Cert" name="save_AsCert" onClick="on_submit_AsCert(this)">
      <input type="hidden" name="postSecurityFlag" value="">
    </tr>  
  </form>  
  <form action=/boaform/formSaveWapiCert method=POST name="saveWAPIUserCert">
  <tr>
    <td width="40%"><b>Get User Cert:</b></td>
    <td width="30%">
      <input class="btnsaveup" type="submit" value="User Cert" name="save_UserCert" onClick="on_submit_UserCert(this)">
      <input type="hidden" name="postSecurityFlag" value="">
    </tr>  
  </form>  
</table>
</blockquote>
</body>
</html>
