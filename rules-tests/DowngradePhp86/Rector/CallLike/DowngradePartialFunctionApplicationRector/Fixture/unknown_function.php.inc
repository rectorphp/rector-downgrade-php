<?php

namespace Rector\Tests\DowngradePhp86\Rector\CallLike\DowngradePartialFunctionApplicationRector\Fixture;

$callback = unknown_function(1, ?, ?);

?>
-----
<?php

namespace Rector\Tests\DowngradePhp86\Rector\CallLike\DowngradePartialFunctionApplicationRector\Fixture;

$callback = (fn($arg1, $arg2) => unknown_function(1, $arg1, $arg2));

?>
