<% SendWebHeadStr();%>
<title>USB Status</title>
</head>
<body>
<div class="intro_main ">
<p class="intro_title">USB Status</p>
<p class="intro_content">This page shows the status of USB device.</p>
</div>

<div class="data_common data_common_notitle">
	<table>
		<% getInfo("usbstate"); %>
	</table>
</div>
</body>
</html>
