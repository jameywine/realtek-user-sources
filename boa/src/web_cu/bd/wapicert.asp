<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<html>
<!-- Copyright (c) Realtek Semiconductor Corp., 2003. All Rights Reserved. -->
<head>
<meta http-equiv="Content-Type" content="text/html" charset="utf-8">
<style type=text/css>
@import url(/style/default.css);
</style>
<title>Get Wapi Cert</title>
<SCRIPT language="javascript" src="../common.js"></SCRIPT>
<script>

function on_action(act)
{
	if (act == 'saveWAPIASCert')
	{
		postTableEncrypt(document.saveWAPIASCert.postSecurityFlag, document.saveWAPIASCert);
		document.saveWAPIASCert.submit();
		return true;
	}
	else if (act == 'saveWAPIUserCert')
	{
		postTableEncrypt(document.saveWAPIUserCert.postSecurityFlag, document.saveWAPIUserCert);
		document.saveWAPIUserCert.submit();
		return true;
	}
	else
		return false;
}
</script>

</head>
<body style="background:#000;color:#fff;">
<blockquote>
  <br>
  <table border="0" cellspacing="4" width="500">
  <form action=/boaform/formSaveWapiCert method=POST name="saveWAPIASCert">
  <tr>
    <td width="40%"><b>Get As Cert:</b></td>
    <td width="30%">
      <input class="btnsaveup" type="submit" value="As Cert" name="save_AsCert" onClick="on_action('saveWAPIASCert')">
	  <input type="hidden" name="postSecurityFlag" value="">
    </tr>  
  </form>  
  <form action=/boaform/formSaveWapiCert method=POST name="saveWAPIUserCert">
  <tr>
    <td width="40%"><b>Get User Cert:</b></td>
    <td width="30%">
      <input class="btnsaveup" type="submit" value="User Cert" name="save_UserCert" onClick="on_action('saveWAPIUserCert')">
  	  <input type="hidden" name="postSecurityFlag" value="">
  </tr>  
  </form>  
</table>
</blockquote>
</body>
</html>
