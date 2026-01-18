<% SendWebHeadStr();%>
<title><% multilang(LANG_LAN_INTERFACE_SETTINGS); %> <% multilang(LANG_HELP); %></title>
</head>
<body>
<div class="intro_main ">
	<p class="intro_title"><% multilang(LANG_LAN_INTERFACE_SETTINGS); %> <% multilang(LANG_HELP); %></p>
	<p class="intro_content"><br></p>
</div>
<div class="column">
	<div class="data_common">
		<table>
			<tr>
				<th width=20%><b>LAN IP Address</b></th>
				<td width=60%>IP address for lan client to access DUT.</td>
			</tr>
			<tr>
				<th width=20%><b>IGMP Snooping</b></th>
				<td width=60%>when disabled, multicast traffic will flood to all lan port</td>
			</tr>
			<tr>
				<th width=20%><b>Ethernet to Wireless Blocking</b></th>
				<td width=60%>prohibit traffic between ethernet and wireless.</td>
			</tr>
		</table>
	</div>
</div>
</body>
</html>
<!-- add end by liuxiao 2008-01-22 -->

