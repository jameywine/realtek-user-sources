<% SendWebHeadStr();%>
<meta http-equiv="refresh" content="10">
<title><% multilang(LANG_PRINTER); %> URL(s)</title>
<script>
</script>
</head>

<body>

<div class="intro_main ">
	<p class="intro_title">Printer URL(s)</p>
	<p class="intro_content"> Printer URL List</p>
</div>
<div class="intro_main ">	
	<p class="intro_content">
		<% printerList(); %>
	</p>	
</div>
<div class="btn_ctl">
	<input class="link_bg" type="button" value="Refresh" name="refresh" onClick="location.reload();">
</div>
</body>
</html>
