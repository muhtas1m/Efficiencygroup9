% fig4_monthly.m - Fig. 4 (slides): heat demand month by month (Role A)
% Group 9: Heat Pump or Boiler? A Running-Cost Calculator for a Derry Home
%
% Reads:  ../results/monthly.dat  month, hours, mean T (C), heat (kWh),
%                                  electricity 35 C flow (kWh), 55 C flow (kWh)
% Writes: fig4_monthly.png (wider: made for a slide)

clear

m = load('../results/monthly.dat');
month = m(:,1);
names = char('Jan', 'Feb', 'Mar', 'Apr', 'May', 'Jun', ...
             'Jul', 'Aug', 'Sep', 'Oct', 'Nov', 'Dec');

figure

% top panel: mean outdoor temperature of each month
subplot(2, 1, 1)
plot(month, m(:,3), 'ko-', 'MarkerFaceColor', 'k')
grid on
axis([0.5 12.5 0 16])
ylabel('Mean outdoor (^\circC)')
set(gca, 'XTick', 1:12, 'XTickLabel', names)

% bottom panel: heat the home needs and the heat pump's electricity
subplot(2, 1, 2)
bar(month, [m(:,4) m(:,5)])              % two columns side by side
grid on
axis([0.5 12.5 0 1.15 * max(m(:,4))])
ylabel('Energy per month (kWh)')
set(gca, 'XTick', 1:12, 'XTickLabel', names)
legend('Heat the home needs', 'Heat pump electricity (35 ^\circC flow)', ...
       'Location', 'north')

set(gcf, 'PaperUnits', 'centimeters', 'PaperPosition', [0 0 16 10])
print('-dpng', '-r300', 'fig4_monthly.png')
fprintf('Saved fig4_monthly.png (January needs %.0f kWh, July %.0f kWh)\n', m(1,4), m(7,4))
