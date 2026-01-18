<%SendWebHeadStr(); %>
<!--<link rel="stylesheet" href="admin/content.css">-->

<SCRIPT>
function clearClick()
{
	 document.formSysLog.xls.isclick = 0;
	 document.formSysLog.xml.isclick = 0;
	 document.formSysLog.txt.isclick = 0;
	 document.formSysLog.cvs.isclick = 0;
}
function on_submit(obj)
{
	clearClick();
	obj.isclick = 1;
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	return true;
}
</SCRIPT>
</head>

<body>
<form action=/boaform/formSysLog method=POST name="formSysLog">
<div class="btn_ctl">
	<input class="link_bg" type="submit" value="xls" name="xls" onClick="return on_submit(this)">
	<input class="link_bg" type="submit" value="xml" name="xml" onClick="return on_submit(this)">
	<input class="link_bg" type="submit" value="txt" name="txt" onClick="return on_submit(this)">
	<input class="link_bg" type="submit" value="cvs" name="cvs" onClick="return on_submit(this)">
</div>
<div class="btn_ctl">
	<input type="hidden" value="/syslog_save_format.asp" name="submit-url">
	<input type="button" value="<% multilang(LANG_CLOSE); %>" name="close" onClick="javascript: window.close();" class="link_bg">
	<input type="hidden" name="postSecurityFlag" value="">
</div>
</form>
<br><br>
</body>
