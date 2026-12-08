<?php

namespace Rector\Tests\DowngradePhp86\Rector\CallLike\DowngradePartialFunctionApplicationRector\Fixture;

$callback = str_replace(?, 'b', strtoupper(?));

?>
-----
<?php

namespace Rector\Tests\DowngradePhp86\Rector\CallLike\DowngradePartialFunctionApplicationRector\Fixture;

$callback = (fn($search) => str_replace($search, 'b', fn($string) => strtoupper($string)));

?>
