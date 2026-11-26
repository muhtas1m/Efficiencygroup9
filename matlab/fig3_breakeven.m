% fig3_breakeven.m - Fig. 3: break-even electricity price against the oil price (Role C)
% Group 9: Heat Pump or Boiler? A Running-Cost Calculator for a Derry Home
%
% The heat pump is cheaper than an oil boiler when the electricity price is
% BELOW its line. The dot is today's prices.
% Reads:  ../results/breakeven.dat  column 1 oil price (p/litre); columns 2 to 5
%         the break-even electricity price (p/kWh) for 35 C flow, 55 C flow,
%         real homes H2 and real homes H4
%         ../results/inputs.dat     H T_bal eta p_elec p_gas p_oil kWh_per_litre
% Writes: fig3_breakeven.png

clear

b   = load('../results/breakeven.dat');
inp = load('../results/inputs.dat');
oil    = b(:,1);
p_elec = inp(4);                         % today's electricity price, p/kWh
p_oil  = inp(6);                         % today's oil price, p/litre

figure
plot(oil, b(:,2), 'b-',  'LineWidth', 1.5)
hold on
plot(oil, b(:,3), 'r--', 'LineWidth', 1.5)
plot(oil, b(:,4), 'k-.', 'LineWidth', 1.5)
plot(oil, b(:,5), 'm:',  'LineWidth', 1.5)
plot([50 140], [p_elec p_elec], 'k-')    % today's electricity price
plot([68 68], [10 75], 'k--')            % lowest oil price in 2026
plot([125 125], [10 75], 'k--')          % highest oil price in 2026
plot(p_oil, p_elec, 'ko', 'MarkerFaceColor', 'k')   % today
hold off

text(70, 13, '2026 oil price range', 'FontSize', 8)
text(52, p_elec + 2, 'Electricity today', 'FontSize', 8)
axis([50 140 10 75])
grid on
xlabel('Heating oil price (p/litre)')
ylabel('Break-even electricity price (p/kWh)')
legend('Model, 35 ^\circC flow', 'Model, 55 ^\circC flow', 'Real homes, H2', ...
       'Real homes, H4', 'Location', 'northwest')

set(gca, 'FontSize', 9)
set(gcf, 'PaperUnits', 'centimeters', 'PaperPosition', [0 0 8.8 6.6])
print('-dpng', '-r300', 'fig3_breakeven.png')
fprintf('Saved fig3_breakeven.png (today: oil %.1f p/litre, electricity %.2f p/kWh)\n', ...
        p_oil, p_elec)
